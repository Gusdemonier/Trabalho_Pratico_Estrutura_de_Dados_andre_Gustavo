#include "match.h"
#include <stdlib.h>

struct match {
    int id;
    int team1_id;
    int team2_id;
    int goals1;
    int goals2;
};

Match *match_create(int id, int team1_id, int team2_id, int goals1, int goals2) {
    Match *m = malloc(sizeof(Match));
    if (!m) return NULL;

    m->id = id;
    m->team1_id = team1_id;
    m->team2_id = team2_id;
    m->goals1 = goals1;
    m->goals2 = goals2;

    return m;
}

void match_destroy(Match *m) {
    free(m);
}

int match_get_id(const Match *m) {
    return m ? m->id : -1;
}

int match_get_team1_id(const Match *m) {
    return m ? m->team1_id : -1;
}

int match_get_team2_id(const Match *m) {
    return m ? m->team2_id : -1;
}

int match_get_goals1(const Match *m) {
    return m ? m->goals1 : 0;
}

int match_get_goals2(const Match *m) {
    return m ? m->goals2 : 0;
}

int match_get_goal_diff(const Match *m) {
    if (!m) return 0;
    int diff = m->goals1 - m->goals2;
    return (diff < 0) ? -diff : diff;
}