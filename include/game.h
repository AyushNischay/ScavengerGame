#ifndef GAME_H
#define GAME_H

#include <stdint.h>
#include <time.h>

#define MAX_CLUES 10
#define MAX_LOCATIONS 10
#define MAX_ANSWER_LEN 64
#define MAX_HINTS 3
#define GAME_TIME_SECONDS 300 // 5 minutes

typedef struct {
    int id;
    const char *name;
    const char *description;
} Location;

typedef struct {
    int id;
    int location_id; // Which location this clue is in
    const char *prompt;
    const char *answer; /* canonical lowercase */
    const char *hints[MAX_HINTS];
    int hint_count;
    int solved; /* 0/1 */
    int base_points;
    int next_location_id; // Where to go after solving
} Clue;

typedef struct {
    int current_location_id;
    int clues_solved;
    int total_clues;
    int score;
    int hints_used_total;
} PlayerState;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int location_count;
    Clue clues[MAX_CLUES];
    int clue_count;
    PlayerState player;
    time_t start_time;
    int time_limit_seconds;
    int running; /* loop flag */
} GameState;

/* Lifecycle */
void game_init(GameState *g);
void game_loop(GameState *g);

/* Command handling */
void game_process_command(GameState *g, const char *line);
void game_print_intro(void);

#endif /* GAME_H */
