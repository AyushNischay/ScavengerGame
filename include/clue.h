#ifndef CLUE_H
#define CLUE_H

#include "game.h"

/* Initializes the static locations and clues. Returns number of clues. */
int clue_load_all(GameState *g);

/* Attempts to solve a clue at the current location; returns points earned or a negative value for errors. */
int clue_attempt_solve(GameState *g, const char *answer, int *already_solved);

/* Retrieves current clue for the player's location or NULL if none available/solved. */
Clue *clue_current(GameState *g);

/* Requests next hint for the current clue; returns const char* or NULL if none left. */
const char *clue_next_hint(GameState *g);

#endif /* CLUE_H */
