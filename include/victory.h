#ifndef VICTORY_H
#define VICTORY_H

#include "world.h"

/* Victory condition management */
int victory_check(World *w);
void victory_set_conditions(World *w, int score, int clues, int *items, int item_count, int location);
float victory_get_progress(World *w);

/* Individual victory checks */
int victory_check_score(World *w);
int victory_check_clues(World *w);
int victory_check_treasure_items(World *w);
int victory_check_final_location(World *w);

/* Defeat conditions */
int defeat_check(World *w);
int defeat_check_time(World *w);
int defeat_check_health(World *w);
int defeat_check_max_attempts(World *w);

/* Display functions */
void victory_display_conditions(World *w);
void victory_display_progress(World *w);
void victory_display_final_stats(World *w);

/* Utility functions */
void victory_initialize_defaults(World *w, GameMode mode);

#endif /* VICTORY_H */