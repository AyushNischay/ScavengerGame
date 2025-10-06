#ifndef MOVEMENT_H
#define MOVEMENT_H

#include "world.h"

/* Movement system */
int movement_can_go(World *w, ExitDirection dir);
int movement_go(World *w, ExitDirection dir);
int movement_get_available_exits(World *w, ExitDirection *exit_array, int max_exits);

/* Movement validation */
int movement_is_direction_valid(ExitDirection dir);
int movement_check_requirements(World *w, Exit *exit);
int movement_has_required_item(World *w, Exit *exit);

/* Display functions */
void movement_display_exits(World *w);
void movement_display_blocked_reason(Exit *exit);

/* Utility functions */
const char *movement_direction_name(ExitDirection dir);
const char *movement_direction_short(ExitDirection dir);
ExitDirection movement_opposite_direction(ExitDirection dir);

#endif /* MOVEMENT_H */