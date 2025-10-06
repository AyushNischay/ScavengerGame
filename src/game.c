#include "game.h"
#include "clue.h"
#include "hints.h"
#include "scoring.h"
#include "util.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

static Location* get_current_location(GameState *g) {
    for(int i = 0; i < g->location_count; ++i) {
        if (g->locations[i].id == g->player.current_location_id) {
            return &g->locations[i];
        }
    }
    return NULL;
}

static void print_current_state(GameState *g) {
    Location *loc = get_current_location(g);
    if (!loc) {
        printf("Error: You are in an unknown location!\n");
        g->running = 0;
        return;
    }

    printf("\n--- %s ---\n", loc->name);
    printf("%s\n", loc->description);

    Clue *c = clue_current(g);
    if(!c) {
        if (g->player.clues_solved == g->player.total_clues) {
            printf("\nCongratulations! You've solved all the clues!\n");
            g->running = 0;
        } else {
            printf("\nThere are no more clues in this location.\n");
        }
        return;
    }
    
    time_t now = time(NULL);
    int time_elapsed = (int)difftime(now, g->start_time);
    int time_remaining = g->time_limit_seconds - time_elapsed;
    if (time_remaining < 0) time_remaining = 0;

    printf("Time Remaining: %d:%02d\n", time_remaining / 60, time_remaining % 60);
    printf("Score: %d\n", g->player.score);
    printf("\nClue: %s\n> ", c->prompt);
}

void game_print_intro(void) {
    printf("=== SCAVENGER HUNT ===\n");
    printf("Solve the clues to advance. You have a limited time!\n");
    printf("Commands: solve <answer>, hint, score, help, quit\n");
}

void game_init(GameState *g) {
    memset(g, 0, sizeof(*g));
    g->running = 1;
    g->time_limit_seconds = GAME_TIME_SECONDS;
    g->start_time = time(NULL);
    
    srand((unsigned int)time(NULL));

    clue_load_all(g);

    if (g->location_count > 0) {
        int start_index = rand() % g->location_count;
        g->player.current_location_id = g->locations[start_index].id;
    } else {
        g->player.current_location_id = 1; // Fallback
    }
}

void game_process_command(GameState *g, const char *line) {
    char buf[256];
    strncpy(buf, line, sizeof(buf)-1); buf[sizeof(buf)-1] = '\0';
    char *p = util_trim(buf);
    if(*p=='\0') { return; }
    if(strncmp(p, "quit", 4)==0) { g->running = 0; return; }
    if(strncmp(p, "help", 4)==0) { game_print_intro(); return; }
    if(strncmp(p, "score", 5)==0) { printf("Current Score: %d\n", g->player.score); return; }
    if(strncmp(p, "hint", 4)==0) {
        const char *h = hints_request(g);
        if(h) printf("Hint: %s\n", h); else printf("No more hints available for this clue.\n");
        return; }
    if(strncmp(p, "solve", 5)==0) {
        char *ans = p+5;
        ans = util_trim(ans);
        if(*ans=='\0') { printf("Usage: solve <answer>\n"); return; }
        int already = 0;
        int pts = clue_attempt_solve(g, ans, &already);
        if(already) { printf("You have already solved this clue.\n"); }
        else if(pts >= 0) {
            printf("Correct! +%d points.\n", pts);
            if (g->player.clues_solved == g->player.total_clues) {
                g->running = 0; // Will be caught at start of next loop
            } else {
                Location* new_loc = get_current_location(g);
                printf("You've unlocked the next location: %s\n", new_loc ? new_loc->name : "???");
            }
        } else if (pts == -1) {
            printf("Incorrect. A penalty of %d points has been applied.\n", INCORRECT_ANSWER_PENALTY);
        } else if (pts == -2) {
            printf("There is no active clue here.\n");
        }
        return; }
    printf("Unknown command. Type 'help'.\n");
}

void game_loop(GameState *g) {
    game_print_intro();
    char line[256];
    while(g->running) {
        time_t now = time(NULL);
        if (difftime(now, g->start_time) >= g->time_limit_seconds) {
            printf("\n\nTime's up! Game over.\n");
            g->running = 0;
            break;
        }

        print_current_state(g);
        if (!g->running) break; // State might change in print_current_state

        if(!fgets(line, sizeof(line), stdin)) break;
        game_process_command(g, line);
    }

    printf("\n=== GAME OVER ===\n");
    printf("Final Score: %d\n", g->player.score);
    printf("Clues Solved: %d / %d\n", g->player.clues_solved, g->player.total_clues);
    printf("Hints Used: %d\n", g->player.hints_used_total);
    printf("Thanks for playing!\n");
}
