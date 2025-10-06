#include "game.h"
#include "clue.h"
#include "hints.h"
#include <stdio.h>
#include <assert.h>

static void test_sequence(void) {
    GameState g; game_init(&g);
    assert(g.player.score == 0);
    Clue *c = clue_current(&g);
    assert(c && c->id == 1);
    int already = 0;
    int pts = clue_attempt_solve(&g, "keyboard", &already);
    assert(pts > 0 && already == 0);
    assert(g.player.score == pts);
    /* take a hint on next clue */
    const char *h = hints_request(&g);
    assert(h != NULL);
    int before = g.player.score;
    /* intentionally wrong answer */
    pts = clue_attempt_solve(&g, "wrong", &already);
    assert(pts < 0);
    /* ensure score not increased by wrong answer */
    assert(g.player.score == before);
}

int main(void) {
    test_sequence();
    printf("All basic tests passed.\n");
    return 0;
}
