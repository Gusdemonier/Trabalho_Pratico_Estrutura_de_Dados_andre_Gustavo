#ifndef MATCHLIST_H
#define MATCHLIST_H

#include "match.h"
#include <stdbool.h>

typedef struct match_list MatchList;

// Cria uma lista encadeada vazia de partidas.
MatchList *matchlist_create(void);

// Libera a lista e todas as partidas nela armazenadas. 
void matchlist_destroy(MatchList *list);

// Retorna a quantidade de partidas na lista. 
int matchlist_size(const MatchList *list);

// Insere uma partida no final da lista. Retorna true em caso de sucesso. 
bool matchlist_append(MatchList *list, Match *match);

// Retorna a partida na posicao index (0 a size - 1), ou NULL se fora dos limites. 
Match *matchlist_get_at(const MatchList *list, int index);

#endif