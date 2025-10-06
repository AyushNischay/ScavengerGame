#include "scoring.h"
#include <stdio.h>

/* Simple scoring for MVP: award base_points. */
int scoring_apply_clue(GameState *g, Clue *c) {
    if(!c) return 0;
    g->player.score += c->base_points;
    return c->base_points;
}

/* Hint penalty: tier_index 0-> -5, 1-> -10, 2-> -15 */
int scoring_apply_hint_penalty(GameState *g, int tier_index) {
    static const int penalties[] = {5,10,15};
    int p = 0;
    if(tier_index >=0 && tier_index < (int)(sizeof(penalties)/sizeof(penalties[0]))) {
        p = penalties[tier_index];
    } else {
        p = 5; /* fallback */
    }
    g->player.score -= p;
    if(g->player.score < 0) g->player.score = 0;
    return -p;
}

int scoring_apply_wrong_answer_penalty(GameState *g) {
    g->player.score -= INCORRECT_ANSWER_PENALTY;
    if (g->player.score < 0) {
        g->player.score = 0;
    }
    return -INCORRECT_ANSWER_PENALTY;
}
