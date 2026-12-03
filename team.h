#ifndef TEAM_H
#define TEAM_H

typedef struct team Team;

// Cria um time com id e nome, iniciando as estatisticas zeradas. 
Team *team_create(int id, const char *name);

// Libera a memoria alocada para o time. 
void team_destroy(Team *t);

// Registra o resultado de uma partida para o time 
void team_record_match(Team *t, int goals_for, int goals_against);

// Consultas basicas do time. 
int team_get_id(const Team *t);
const char *team_get_name(const Team *t);
int team_get_wins(const Team *t);
int team_get_draws(const Team *t);
int team_get_losses(const Team *t);
int team_get_goals_for(const Team *t);
int team_get_goals_against(const Team *t);

// Calculados sob demanda (nunca armazenados na struct): S = GM - GS, PG = 3V + E. 
int team_get_goal_diff(const Team *t);
int team_get_points(const Team *t);

#endif