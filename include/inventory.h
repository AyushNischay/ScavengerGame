#ifndef INVENTORY_H
#define INVENTORY_H

#include "world.h"

/* Inventory management */
int inventory_add(Player *p, int item_id, int quantity);
int inventory_remove(Player *p, int item_id, int quantity);
int inventory_has_item(Player *p, int item_id);
int inventory_get_count(Player *p, int item_id);
int inventory_is_full(Player *p);
int inventory_get_free_slots(Player *p);

/* Inventory operations */
InventorySlot *inventory_find_slot(Player *p, int item_id);
int inventory_get_total_items(Player *p);
void inventory_sort(Player *p);
void inventory_compact(Player *p);

/* Display functions */
void inventory_display(World *w, Player *p);
void inventory_display_summary(World *w, Player *p);
void inventory_display_by_type(World *w, Player *p, ItemType type);

/* Utility functions */
int inventory_get_value_total(World *w, Player *p);
int inventory_count_by_type(World *w, Player *p, ItemType type);

#endif /* INVENTORY_H */