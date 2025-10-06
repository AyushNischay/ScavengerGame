#ifndef CLUE_SYSTEM_H
#define CLUE_SYSTEM_H

#include "world.h"

/* Clue system management */
int clue_system_get_available(World *w, int **clue_ids);
int clue_system_check_dependencies(World *w, Clue *clue);
int clue_system_attempt_solve(World *w, int clue_id, const char *answer);
void clue_system_apply_rewards(World *w, Clue *clue);
const char *clue_system_get_hint(World *w, int clue_id);

/* Clue validation */
int clue_system_can_attempt(World *w, int clue_id);
int clue_system_has_prerequisites(World *w, Clue *clue);
int clue_system_has_required_items(World *w, Clue *clue);
int clue_system_at_required_location(World *w, Clue *clue);

/* Clue state management */
void clue_system_set_state(World *w, int clue_id, ClueState state);
ClueState clue_system_get_state(World *w, int clue_id);
void clue_system_update_dependencies(World *w);

/* Display functions */
void clue_system_display_available(World *w);
void clue_system_display_clue(World *w, int clue_id);
void clue_system_display_progress(World *w);

/* Utility functions */
const char *clue_type_name(ClueType type);
const char *clue_state_name(ClueState state);
int clue_system_count_solved(World *w);
int clue_system_count_available(World *w);

#endif /* CLUE_SYSTEM_H */