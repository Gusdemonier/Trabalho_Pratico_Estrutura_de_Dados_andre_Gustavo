#include "teamlist.h"
#include <stdlib.h>

typedef struct team_node {
    Team *team;
    struct team_node *prev;
    struct team_node *next;
} TeamNode;

struct team_list {
    TeamNode *head;
    TeamNode *tail;
    int size;
};

/* Retorna < 0 se 'a' deve vir antes de 'b' na classificacao,
   > 0 se 'b' deve vir antes de 'a', e 0 se forem equivalentes. */
static int compare_teams_rank(const Team *a, const Team *b) {
    int pg_a = team_get_points(a), pg_b = team_get_points(b);
    if (pg_a != pg_b) return (pg_a > pg_b) ? -1 : 1;

    int v_a = team_get_wins(a), v_b = team_get_wins(b);
    if (v_a != v_b) return (v_a > v_b) ? -1 : 1;

    int s_a = team_get_goal_diff(a), s_b = team_get_goal_diff(b);
    if (s_a != s_b) return (s_a > s_b) ? -1 : 1;

    int gm_a = team_get_goals_for(a), gm_b = team_get_goals_for(b);
    if (gm_a != gm_b) return (gm_a > gm_b) ? -1 : 1;

    int id_a = team_get_id(a), id_b = team_get_id(b);
    if (id_a != id_b) return (id_a < id_b) ? -1 : 1;

    return 0;
}

static TeamNode *create_node(Team *team) {
    TeamNode *node = malloc(sizeof(TeamNode));
    if (!node) return NULL;
    node->team = team;
    node->prev = NULL;
    node->next = NULL;
    return node;
}

TeamList *teamlist_create(void) {
    TeamList *list = malloc(sizeof(TeamList));
    if (!list) return NULL;
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void teamlist_destroy(TeamList *list, bool destroy_teams) {
    if (!list) return;

    TeamNode *curr = list->head;
    while (curr) {
        TeamNode *next = curr->next;
        if (destroy_teams) {
            team_destroy(curr->team);
        }
        free(curr);
        curr = next;
    }

    free(list);
}

int teamlist_size(const TeamList *list) {
    return list ? list->size : 0;
}

bool teamlist_append(TeamList *list, Team *team) {
    if (!list || !team) return false;

    TeamNode *node = create_node(team);
    if (!node) return false;

    if (!list->tail) {
        list->head = node;
        list->tail = node;
    } else {
        node->prev = list->tail;
        list->tail->next = node;
        list->tail = node;
    }

    list->size++;
    return true;
}

bool teamlist_insert_sorted(TeamList *list, Team *team) {
    if (!list || !team) return false;

    TeamNode *node = create_node(team);
    if (!node) return false;

    if (!list->head) {
        list->head = node;
        list->tail = node;
        list->size++;
        return true;
    }

    TeamNode *curr = list->head;
    while (curr && compare_teams_rank(node->team, curr->team) >= 0) {
        curr = curr->next;
    }

    if (!curr) {
        /* Insere no fim */
        node->prev = list->tail;
        list->tail->next = node;
        list->tail = node;
    } else if (!curr->prev) {
        /* Insere no inicio */
        node->next = list->head;
        list->head->prev = node;
        list->head = node;
    } else {
        /* Insere no meio, antes de curr */
        node->prev = curr->prev;
        node->next = curr;
        curr->prev->next = node;
        curr->prev = node;
    }

    list->size++;
    return true;
}

Team *teamlist_find_by_id(const TeamList *list, int id) {
    if (!list) return NULL;

    for (TeamNode *curr = list->head; curr; curr = curr->next) {
        if (team_get_id(curr->team) == id) {
            return curr->team;
        }
    }
    return NULL;
}

Team *teamlist_get_at(const TeamList *list, int index) {
    if (!list || index < 0 || index >= list->size) return NULL;

    int i = 0;
    for (TeamNode *curr = list->head; curr; curr = curr->next, i++) {
        if (i == index) {
            return curr->team;
        }
    }
    return NULL;
}