#ifndef LOCATION_H
#define LOCATION_H

#include "world.h"

/* Location management */
Location *location_get(World *w, int id);
int location_add_item(World *w, int loc_id, int item_id);
int location_remove_item(World *w, int loc_id, int item_id);
Exit *location_get_exit(Location *loc, ExitDirection dir);
int location_is_exit_available(World *w, Location *loc, ExitDirection dir);
void location_discover(World *w, int loc_id);

/* Display functions */
void location_display(World *w, int loc_id);
void location_display_detailed(World *w, int loc_id);
void location_display_exits(Location *loc);
void location_display_items(World *w, Location *loc);
void location_display_clues(World *w, Location *loc);

/* Utility functions */
int location_has_item(World *w, int loc_id, int item_id);
int location_count_items(Location *loc);
const char *exit_direction_name(ExitDirection dir);
ExitDirection parse_direction(const char *input);

#endif /* LOCATION_H */