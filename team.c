#include "team.h"
#include <stdlib.h>
#include <string.h>

struct team {
    int id;
    char *name;
    int wins;
    int draws;
    int losses;
    int goals_for;
    int goals_against;
};

Team *team_create(int id, const char *name) {
    if (!name) return NULL;

    Team *t = malloc(sizeof(Team));
    if (!t) return NULL;

    t->name = malloc(strlen(name) + 1);
    if (!t->name) {
        free(t);
        return NULL;
    }

    strcpy(t->name, name);
    t->id = id;
    t->wins = 0;
    t->draws = 0;
    t->losses = 0;
    t->goals_for = 0;
    t->goals_against = 0;

    return t;
}

void team_destroy(Team *t) {
    if (!t) return;
    free(t->name);
    free(t);
}

void team_record_match(Team *t, int goals_for, int goals_against) {
    if (!t) return;

    t->goals_for += goals_for;
    t->goals_against += goals_against;

    if (goals_for > goals_against) {
        t->wins++;
    } else if (goals_for < goals_against) {
        t->losses++;
    } else {
        t->draws++;
    }
}

int team_get_id(const Team *t) {
    return t ? t->id : -1;
}

const char *team_get_name(const Team *t) {
    return t ? t->name : NULL;
}

int team_get_wins(const Team *t) {
    return t ? t->wins : 0;
}

int team_get_draws(const Team *t) {
    return t ? t->draws : 0;
}

int team_get_losses(const Team *t) {
    return t ? t->losses : 0;
}

int team_get_goals_for(const Team *t) {
    return t ? t->goals_for : 0;
}

int team_get_goals_against(const Team *t) {
    return t ? t->goals_against : 0;
}

int team_get_goal_diff(const Team *t) {
    if (!t) return 0;
    return t->goals_for - t->goals_against;
}

int team_get_points(const Team *t) {
    if (!t) return 0;
    return 3 * t->wins + t->draws;
}