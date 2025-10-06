#include "clue.h"
#include "util.h"
#include "scoring.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

// Larger pool of clues (expandable)
static const Clue CLUE_POOL[] = {
    { .id=1, .location_id=0, .prompt="I have keys but no locks. I have space but no rooms. You can enter but can’t go outside. What am I?", .answer="keyboard", .hints={"It's part of a computer.", "You press it a lot.", "It has letters."}, .hint_count=3, .solved=0, .base_points=50, .next_location_id=0 },
    { .id=2, .location_id=0, .prompt="I speak without a mouth and hear without ears. What am I?", .answer="echo", .hints={"It repeats.", "Mountains help it.", "Shouting helps you notice it."}, .hint_count=3, .solved=0, .base_points=40, .next_location_id=0 },
    { .id=3, .location_id=0, .prompt="What has to be broken before you can use it?", .answer="egg", .hints={"Fragile.", "Breakfast.", "Shell."}, .hint_count=3, .solved=0, .base_points=40, .next_location_id=0 },
    { .id=4, .location_id=0, .prompt="I’m tall when I’m young, and I’m short when I’m old. What am I?", .answer="candle", .hints={"It melts.", "Wax.", "Light."}, .hint_count=3, .solved=0, .base_points=40, .next_location_id=0 },
    { .id=5, .location_id=0, .prompt="What month of the year has 28 days?", .answer="all", .hints={"Trick question.", "Not just February.", "Every month has it."}, .hint_count=3, .solved=0, .base_points=30, .next_location_id=0 },
    { .id=6, .location_id=0, .prompt="What can you catch but not throw?", .answer="cold", .hints={"It's an illness.", "You get it from weather.", "It makes you shiver."}, .hint_count=3, .solved=0, .base_points=35, .next_location_id=0 },
    { .id=7, .location_id=0, .prompt="What has a head, a tail, is brown, and has no legs?", .answer="penny", .hints={"It's money.", "It's a coin.", "It's copper-colored."}, .hint_count=3, .solved=0, .base_points=45, .next_location_id=0 },
    { .id=8, .location_id=0, .prompt="What gets wetter as it dries?", .answer="towel", .hints={"It's used in the bathroom.", "It's made of fabric.", "It absorbs water."}, .hint_count=3, .solved=0, .base_points=40, .next_location_id=0 },
    { .id=9, .location_id=0, .prompt="What has one eye but can’t see?", .answer="needle", .hints={"It's used for sewing.", "It's sharp.", "It has a hole."}, .hint_count=3, .solved=0, .base_points=35, .next_location_id=0 },
    { .id=10, .location_id=0, .prompt="What has a neck but no head?", .answer="bottle", .hints={"It's used for drinking.", "It's made of glass.", "It holds liquid."}, .hint_count=3, .solved=0, .base_points=40, .next_location_id=0 },
    { .id=11, .location_id=0, .prompt="What can travel around the world while staying in a corner?", .answer="stamp", .hints={"It's on mail.", "It's small and square.", "It's adhesive."}, .hint_count=3, .solved=0, .base_points=45, .next_location_id=0 },
    { .id=12, .location_id=0, .prompt="What has many teeth but can’t bite?", .answer="comb", .hints={"It's used for hair.", "It's plastic or metal.", "It has prongs."}, .hint_count=3, .solved=0, .base_points=35, .next_location_id=0 },
    { .id=13, .location_id=0, .prompt="What has a bottom at the top?", .answer="leg", .hints={"It's part of the body.", "It's used for walking.", "It has a knee."}, .hint_count=3, .solved=0, .base_points=30, .next_location_id=0 },
    { .id=14, .location_id=0, .prompt="What can you break without touching it?", .answer="promise", .hints={"It's not physical.", "It's a commitment.", "It's made with words."}, .hint_count=3, .solved=0, .base_points=40, .next_location_id=0 },
    { .id=15, .location_id=0, .prompt="What has a ring but no finger?", .answer="telephone", .hints={"It's used for calling.", "It has a dial or buttons.", "It rings."}, .hint_count=3, .solved=0, .base_points=45, .next_location_id=0 },
};
#define CLUE_POOL_SIZE (sizeof(CLUE_POOL) / sizeof(CLUE_POOL[0]))

int clue_load_all(GameState *g) {
    if(!g) return 0;
    int loc_idx = 0;
    int clue_idx = 0;

    // Locations (fixed)
    g->locations[loc_idx++] = (Location){.id=1, .name="The Ancient Library", .description="A dusty room filled with ancient tomes. A single pedestal stands in the center."};
    g->locations[loc_idx++] = (Location){.id=2, .name="The Sunken Grotto", .description="A damp cave where water drips from the ceiling. A faint light glows from a fissure."};
    g->locations[loc_idx++] = (Location){.id=3, .name="The Whispering Garden", .description="A garden of strange, luminescent plants that seem to hum with a low energy."};
    g->locations[loc_idx++] = (Location){.id=4, .name="The Clockwork Tower", .description="A room filled with the sound of ticking and whirring gears of a giant clock."};
    g->locations[loc_idx++] = (Location){.id=5, .name="The Starfall Observatory", .description="A circular room with a grand telescope pointed at the ceiling, which is a dome of glass."};
    g->location_count = loc_idx;

    // Randomly select 5 clues from the pool
    int selected_indices[MAX_CLUES];
    int selected_count = 0;
    int used[CLUE_POOL_SIZE] = {0}; // Track used indices

    while (selected_count < MAX_CLUES && selected_count < (int)CLUE_POOL_SIZE) {
        int rand_idx = rand() % CLUE_POOL_SIZE;
        if (!used[rand_idx]) {
            used[rand_idx] = 1;
            selected_indices[selected_count++] = rand_idx;
        }
    }

    // Assign selected clues to locations in sequence
    for (int i = 0; i < selected_count; i++) {
        Clue c = CLUE_POOL[selected_indices[i]];
        c.location_id = g->locations[i].id; // Assign to location i+1
        c.next_location_id = (i < selected_count - 1) ? g->locations[i+1].id : -1; // Next location or end
        g->clues[clue_idx++] = c;
    }

    g->clue_count = clue_idx;
    g->player.total_clues = clue_idx;
    return clue_idx;
}

Clue *clue_current(GameState *g) {
    if(!g) return NULL;
    for(int i = 0; i < g->clue_count; ++i) {
        if(g->clues[i].location_id == g->player.current_location_id && !g->clues[i].solved) {
            return &g->clues[i];
        }
    }
    return NULL; // No unsolved clue at this location
}

int clue_attempt_solve(GameState *g, const char *answer, int *already_solved) {
    Clue *c = clue_current(g);
    if(already_solved) *already_solved = 0;
    if(!c) return -2; // No clue to solve here
    if(c->solved) { if(already_solved) *already_solved = 1; return -1; }
    if(!answer) return -1;
    char buf[128];
    strncpy(buf, answer, sizeof(buf)-1);
    buf[sizeof(buf)-1] = '\0';
    char *trim = util_trim(buf);
    util_strlower(trim);

    if(util_stricmp(trim, c->answer) == 0) {
        c->solved = 1;
        g->player.clues_solved++;
        int gained = scoring_apply_clue(g, c);
        
        // Move to next location
        if (c->next_location_id != -1) {
            g->player.current_location_id = c->next_location_id;
        } else {
            // Last clue solved
            g->running = 0;
        }
        return gained;
    } else {
        scoring_apply_wrong_answer_penalty(g);
        return -1;
    }
}

const char *clue_next_hint(GameState *g) {
    Clue *c = clue_current(g);
    if(!c) return NULL;
    
    // This logic is flawed for multiple clues. For now, it works with one clue per location.
    // A better approach would be to track hints used per-clue.
    int hints_for_this_clue = 0;
    // A simple but incorrect way to find which hint to show next.
    // This needs to be refactored if multiple clues are active.
    if (g->player.hints_used_total < c->hint_count) {
        hints_for_this_clue = g->player.hints_used_total; // Simplified for linear game
    } else {
        return NULL;
    }

    if(hints_for_this_clue < c->hint_count) {
        const char *h = c->hints[hints_for_this_clue];
        scoring_apply_hint_penalty(g, hints_for_this_clue);
        g->player.hints_used_total++;
        return h;
    }
    
    return NULL;
}
