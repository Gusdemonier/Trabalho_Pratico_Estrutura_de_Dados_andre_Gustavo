#include "team.h"
#include "teamlist.h"
#include "match.h"
#include "matchlist.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define TOTAL_TEAMS 10
#define TOTAL_MATCHES 45
#define LINE_BUF_SIZE 256


static void strip_newline(char *str) {
    if (!str) return;
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[--len] = '\0';
    }
}

// Conta quantos caracteres Unicode existem numa string UTF-8,
   
static size_t utf8_len(const char *s) {
    if (!s) return 0;
    size_t count = 0;
    for (const unsigned char *p = (const unsigned char *)s; *p; p++) {
        if ((*p & 0xC0) != 0x80) {
            count++;
        }
    }
    return count;
}

// Imprime uma string alinhada
static void print_padded_left(FILE *out, const char *s, size_t width) {
    fputs(s ? s : "", out);
    size_t len = utf8_len(s);
    while (len < width) {
        fputc(' ', out);
        len++;
    }
}

// Carrega times.csv (ignorando o cabecalho) para uma TeamList.
static bool load_teams(const char *filename, TeamList *teams) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Erro ao abrir arquivo de times");
        return false;
    }

    char line[LINE_BUF_SIZE];
    bool first_line = true;

    while (fgets(line, sizeof(line), fp)) {
        strip_newline(line);
        if (line[0] == '\0') continue;

        if (first_line) {
            first_line = false;
            continue;
        }

        char *comma = strchr(line, ',');
        if (!comma) continue;

        *comma = '\0';
        int id = atoi(line);
        const char *name = comma + 1;

        Team *t = team_create(id, name);
        if (!t || !teamlist_append(teams, t)) {
            team_destroy(t);
            fclose(fp);
            return false;
        }
    }

    fclose(fp);
    return true;
}

// Carrega partidas.csv (ignorando o cabecalho) para uma MatchList.
static bool load_matches(const char *filename, MatchList *matches) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Erro ao abrir arquivo de partidas");
        return false;
    }

    char line[LINE_BUF_SIZE];
    bool first_line = true;

    while (fgets(line, sizeof(line), fp)) {
        strip_newline(line);
        if (line[0] == '\0') continue;

        if (first_line) {
            first_line = false;
            continue;
        }

        int id, t1, t2, g1, g2;
        if (sscanf(line, "%d,%d,%d,%d,%d", &id, &t1, &t2, &g1, &g2) == 5) {
            Match *m = match_create(id, t1, t2, g1, g2);
            if (!m || !matchlist_append(matches, m)) {
                match_destroy(m);
                fclose(fp);
                return false;
            }
        }
    }

    fclose(fp);
    return true;
}
// Atualiza as estatisticas dos times com base em todas as partidas. 
static void compute_standings(TeamList *teams, const MatchList *matches) {
    int n_matches = matchlist_size(matches);
    for (int i = 0; i < n_matches; i++) {
        Match *m = matchlist_get_at(matches, i);
        if (!m) continue;

        Team *t1 = teamlist_find_by_id(teams, match_get_team1_id(m));
        Team *t2 = teamlist_find_by_id(teams, match_get_team2_id(m));
        int g1 = match_get_goals1(m);
        int g2 = match_get_goals2(m);

        if (t1) team_record_match(t1, g1, g2);
        if (t2) team_record_match(t2, g2, g1);
    }
}

// Monta uma nova lista ordenada pelos criterios oficiais.
static TeamList *build_ranked_list(const TeamList *teams) {
    TeamList *ranked = teamlist_create();
    if (!ranked) return NULL;

    int n = teamlist_size(teams);
    for (int i = 0; i < n; i++) {
        Team *t = teamlist_get_at(teams, i);
        if (!teamlist_insert_sorted(ranked, t)) {
            teamlist_destroy(ranked, false);
            return NULL;
        }
    }

    return ranked;
}

// Imprime tabela e resumo no stdout, e grava classificacao.csv. 
static bool write_reports(const TeamList *ranked, const MatchList *matches, const char *csv_out) {
    int n_teams = teamlist_size(ranked);
    int n_matches = matchlist_size(matches);

    // Descobre maior largura visual do nome para alinhar a coluna Time. 
    size_t name_col_width = strlen("Time");
    for (int i = 0; i < n_teams; i++) {
        const Team *t = teamlist_get_at(ranked, i);
        size_t w = utf8_len(team_get_name(t));
        if (w > name_col_width) name_col_width = w;
    }

    // Impressao da tabela no terminal 
    printf("%-3s %-2s ", "Pos", "ID");
    print_padded_left(stdout, "Time", name_col_width);
    printf(" %2s %2s %2s %3s %3s %3s %3s\n", "V", "E", "D", "GM", "GS", "S", "PG");

    for (int i = 0; i < n_teams; i++) {
        const Team *t = teamlist_get_at(ranked, i);
        printf("%-3d %-2d ", i + 1, team_get_id(t));
        print_padded_left(stdout, team_get_name(t), name_col_width);
        printf(" %2d %2d %2d %3d %3d %3d %3d\n",
               team_get_wins(t),
               team_get_draws(t),
               team_get_losses(t),
               team_get_goals_for(t),
               team_get_goals_against(t),
               team_get_goal_diff(t),
               team_get_points(t));
    }

    // Resumo do campeonato 
    printf("\n===== Resumo do campeonato =====\n");
    printf("Partidas disputadas: %d de %d\n", n_matches, TOTAL_MATCHES);

    if (n_matches == 0) {
        printf("Nenhuma partida foi disputada ainda.\n");
    } else if (n_teams > 0) {
        const Team *first = teamlist_get_at(ranked, 0);
        const char *label = (n_matches >= TOTAL_MATCHES) ? "Campeao" : "Lider";
        printf("%s: %s (%d pontos)\n", label, team_get_name(first), team_get_points(first));

        // Melhor ataque e melhor defesa: ranked ja esta ordenado
           
        const Team *best_attack = first;
        const Team *best_defense = first;

        for (int i = 1; i < n_teams; i++) {
            const Team *curr = teamlist_get_at(ranked, i);
            if (team_get_goals_for(curr) > team_get_goals_for(best_attack)) {
                best_attack = curr;
            }
            if (team_get_goals_against(curr) < team_get_goals_against(best_defense)) {
                best_defense = curr;
            }
        }

        printf("Melhor ataque: %s (%d gols marcados)\n",
               team_get_name(best_attack), team_get_goals_for(best_attack));
        printf("Melhor defesa: %s (%d gols sofridos)\n",
               team_get_name(best_defense), team_get_goals_against(best_defense));

        // Maior goleada
        Match *biggest_match = matchlist_get_at(matches, 0);
        int max_diff = match_get_goal_diff(biggest_match);

        for (int i = 1; i < n_matches; i++) {
            Match *m = matchlist_get_at(matches, i);
            int diff = match_get_goal_diff(m);
            if (diff > max_diff) {
                max_diff = diff;
                biggest_match = m;
            }
        }

        if (max_diff > 0 && biggest_match) {
            const Team *m_t1 = teamlist_find_by_id(ranked, match_get_team1_id(biggest_match));
            const Team *m_t2 = teamlist_find_by_id(ranked, match_get_team2_id(biggest_match));
            const char *n1 = m_t1 ? team_get_name(m_t1) : "Time1";
            const char *n2 = m_t2 ? team_get_name(m_t2) : "Time2";
            printf("Maior goleada: %s %d x %d %s\n",
                   n1, match_get_goals1(biggest_match), match_get_goals2(biggest_match), n2);
        }
    }

    // Gravacao de classificacao.csv 
    FILE *out_csv = fopen(csv_out, "w");
    if (!out_csv) {
        perror("Erro ao gravar classificacao.csv");
        return false;
    }

    fprintf(out_csv, "Pos,ID,Time,V,E,D,GM,GS,S,PG\n");
    for (int i = 0; i < n_teams; i++) {
        const Team *t = teamlist_get_at(ranked, i);
        fprintf(out_csv, "%d,%d,%s,%d,%d,%d,%d,%d,%d,%d\n",
                i + 1,
                team_get_id(t),
                team_get_name(t),
                team_get_wins(t),
                team_get_draws(t),
                team_get_losses(t),
                team_get_goals_for(t),
                team_get_goals_against(t),
                team_get_goal_diff(t),
                team_get_points(t));
    }

    fclose(out_csv);
    return true;
}

int main(void) {
    TeamList *teams = teamlist_create();
    MatchList *matches = matchlist_create();

    if (!teams || !matches) {
        teamlist_destroy(teams, true);
        matchlist_destroy(matches);
        return EXIT_FAILURE;
    }

    if (!load_teams("times.csv", teams) || !load_matches("partidas.csv", matches)) {
        teamlist_destroy(teams, true);
        matchlist_destroy(matches);
        return EXIT_FAILURE;
    }

    compute_standings(teams, matches);

    TeamList *ranked = build_ranked_list(teams);
    if (!ranked) {
        teamlist_destroy(teams, true);
        matchlist_destroy(matches);
        return EXIT_FAILURE;
    }

    bool ok = write_reports(ranked, matches, "classificacao.csv");

    teamlist_destroy(ranked, false);
    teamlist_destroy(teams, true);
    matchlist_destroy(matches);

    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}