#ifndef HINTS_H
#define HINTS_H

#include "game.h"

/* Returns next hint string or NULL if no more for current clue. Applies scoring penalty. */
const char *hints_request(GameState *g);

#endif /* HINTS_H */
