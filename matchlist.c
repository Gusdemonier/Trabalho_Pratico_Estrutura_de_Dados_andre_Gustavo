#include "matchlist.h"
#include <stdlib.h>

typedef struct match_node {
    Match *match;
    struct match_node *next;
} MatchNode;

struct match_list {
    MatchNode *head;
    MatchNode *tail;
    int size;
};

static MatchNode *create_node(Match *match) {
    MatchNode *node = malloc(sizeof(MatchNode));
    if (!node) return NULL;
    node->match = match;
    node->next = NULL;
    return node;
}

MatchList *matchlist_create(void) {
    MatchList *list = malloc(sizeof(MatchList));
    if (!list) return NULL;
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void matchlist_destroy(MatchList *list) {
    if (!list) return;

    MatchNode *curr = list->head;
    while (curr) {
        MatchNode *next = curr->next;
        match_destroy(curr->match);
        free(curr);
        curr = next;
    }

    free(list);
}

int matchlist_size(const MatchList *list) {
    return list ? list->size : 0;
}

bool matchlist_append(MatchList *list, Match *match) {
    if (!list || !match) return false;

    MatchNode *node = create_node(match);
    if (!node) return false;

    if (!list->tail) {
        list->head = node;
        list->tail = node;
    } else {
        list->tail->next = node;
        list->tail = node;
    }

    list->size++;
    return true;
}

Match *matchlist_get_at(const MatchList *list, int index) {
    if (!list || index < 0 || index >= list->size) return NULL;

    int i = 0;
    for (MatchNode *curr = list->head; curr; curr = curr->next, i++) {
        if (i == index) {
            return curr->match;
        }
    }
    return NULL;
}