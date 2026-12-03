#ifndef MATCH_H
#define MATCH_H

typedef struct match Match;

// Cria uma partida com ID, IDs dos dois times e placar. 
Match *match_create(int id, int team1_id, int team2_id, int goals1, int goals2);

// Libera a memoria alocada para a partida. 
void match_destroy(Match *m);

// Consultas dos campos da partida. 
int match_get_id(const Match *m);
int match_get_team1_id(const Match *m);
int match_get_team2_id(const Match *m);
int match_get_goals1(const Match *m);
int match_get_goals2(const Match *m);


int match_get_goal_diff(const Match *m);

#endif