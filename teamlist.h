#ifndef TEAMLIST_H
#define TEAMLIST_H

#include "team.h"
#include <stdbool.h>

typedef struct team_list TeamList;

// Cria uma lista duplamente encadeada vazia de times. 
TeamList *teamlist_create(void);

// Libera a lista; se destroy_teams for true, tambem libera cada Team. 
void teamlist_destroy(TeamList *list, bool destroy_teams);

// Retorna a quantidade de times na lista. 
int teamlist_size(const TeamList *list);

// Insere um time no final da lista. Retorna true em caso de sucesso. 
bool teamlist_append(TeamList *list, Team *team);

// Insere um time mantendo a ordem da classificacao (PG, V, S, GM desc; ID asc). 
bool teamlist_insert_sorted(TeamList *list, Team *team);

// Busca o time pelo ID, retorna NULL se nao encontrar. 
Team *teamlist_find_by_id(const TeamList *list, int id);

// Retorna o time na posicao index (0 a size - 1), ou NULL se fora dos limites. 
Team *teamlist_get_at(const TeamList *list, int index);

#endif