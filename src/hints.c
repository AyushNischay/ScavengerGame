#include "hints.h"
#include "clue.h"

const char *hints_request(GameState *g) {
    return clue_next_hint(g);
}
