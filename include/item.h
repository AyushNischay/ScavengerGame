#ifndef ITEM_H
#define ITEM_H

#include "world.h"

/* Item management */
Item *item_get(World *w, int id);
Item *item_find_by_name(World *w, const char *name, int location_id);
int item_can_combine(World *w, int item1_id, int item2_id);
int item_combine(World *w, int item1_id, int item2_id);
int item_use(World *w, int item_id, int target_id);

/* Item properties */
int item_is_key(Item *item);
int item_is_consumable(Item *item);
int item_is_treasure(Item *item);
int item_can_unlock(Item *item, int target_id);

/* Display functions */
void item_display(Item *item);
void item_display_detailed(Item *item);

/* Utility functions */
const char *item_type_name(ItemType type);

#endif /* ITEM_H */