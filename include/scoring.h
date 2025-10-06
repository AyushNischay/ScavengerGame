#ifndef SCORING_H
#define SCORING_H

#include "game.h"

#define INCORRECT_ANSWER_PENALTY 10

int scoring_apply_clue(GameState *g, Clue *c);
int scoring_apply_hint_penalty(GameState *g, int tier_index);
int scoring_apply_wrong_answer_penalty(GameState *g);

#endif /* SCORING_H */
