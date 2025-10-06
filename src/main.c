#include "game.h"
#include <stdio.h>

int main(void) {
    GameState g;
    game_init(&g);
    game_loop(&g);
    return 0;
}
