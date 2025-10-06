#ifndef WORLD_H
#define WORLD_H

#include <stdint.h>

#define MAX_EXITS 6          
#define MAX_LOCATION_ITEMS 10
#define MAX_LOCATION_CLUES 5
#define MAX_LOCATIONS 100
#define MAX_ITEMS 200
#define MAX_ITEM_NAME 32
#define MAX_ITEM_DESC 128
#define MAX_INVENTORY 20
#define MAX_PLAYER_NAME 32
#define MAX_CLUE_DEPENDENCIES 5
#define MAX_CLUE_REWARDS 3

typedef enum {
    EXIT_NORTH = 0, EXIT_SOUTH, EXIT_EAST, EXIT_WEST, EXIT_UP, EXIT_DOWN
} ExitDirection;

typedef enum {
    ITEM_NORMAL = 0,
    ITEM_KEY,               
    ITEM_CONSUMABLE,        
    ITEM_QUEST,             
    ITEM_TOOL,              
    ITEM_TREASURE           
} ItemType;

typedef enum {
    CLUE_RIDDLE = 0,        
    CLUE_OBSERVATION,       
    CLUE_ITEM_COMBINATION,  
    CLUE_SEQUENCE,          
    CLUE_CIPHER,            
    CLUE_MATH,              
    CLUE_MEMORY             
} ClueType;

typedef enum {
    CLUE_STATE_LOCKED = 0,  
    CLUE_STATE_AVAILABLE,   
    CLUE_STATE_ATTEMPTED,   
    CLUE_STATE_SOLVED       
} ClueState;

typedef enum {
    GAME_MODE_LINEAR = 0,
    GAME_MODE_EXPLORATION,
    GAME_MODE_PUZZLE_FOCUS,
    GAME_MODE_TIME_ATTACK,
    GAME_MODE_SURVIVAL
} GameMode;

typedef enum {
    GAME_STATE_MENU = 0,
    GAME_STATE_PLAYING,
    GAME_STATE_PAUSED,
    GAME_STATE_VICTORY,
    GAME_STATE_DEFEAT,
    GAME_STATE_QUIT
} GameState;

typedef struct {
    int destination_id;      
    int is_locked;          
    int required_item_id;   
    char *description;      
} Exit;

typedef struct {
    int id;
    char *name;             
    char *description;      
    char *short_desc;       
    Exit exits[MAX_EXITS];
    int item_ids[MAX_LOCATION_ITEMS];    
    int item_count;
    int clue_ids[MAX_LOCATION_CLUES];    
    int clue_count;
    int discovered;         
    int special_flags;      
} Location;

typedef struct {
    int id;
    char name[MAX_ITEM_NAME];
    char description[MAX_ITEM_DESC];
    ItemType type;
    int value;              
    int consumable;         
    int combinable_with;    
    int unlock_target;      
    int hidden;             
} Item;

typedef struct {
    int id;
    char *prompt;
    char **acceptable_answers;
    int answer_count;
    ClueType type;
    ClueState state;
    
    int required_items[MAX_CLUE_DEPENDENCIES];
    int required_item_count;
    int required_location_id;     
    int prerequisite_clues[MAX_CLUE_DEPENDENCIES];
    int prerequisite_count;
    
    int reward_items[MAX_CLUE_REWARDS];
    int reward_item_count;
    int reward_points;
    int unlocks_location_id;      
    
    char **hints;
    int hint_count;
    int hints_used;
    
    int difficulty_level;         
    int time_limit;              
    int max_attempts;            
    int attempts_used;
} Clue;

typedef struct {
    int item_id;
    int quantity;               
} InventorySlot;

typedef struct {
    char name[MAX_PLAYER_NAME];
    int current_location_id;
    InventorySlot inventory[MAX_INVENTORY];
    int inventory_count;
    
    int score;
    int total_hints_used;
    int clues_solved;
    int locations_discovered;
    int items_collected;
    int moves_made;
    
    int health;                 
    int energy;                 
    int hint_tokens;            
    
    int time_remaining;         
    int turn_count;
    int start_time;             
} Player;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int location_count;
    Item items[MAX_ITEMS];
    int item_count;
    Clue *clues;               
    int clue_count;
    
    Player player;
    
    GameMode mode;
    GameState state;
    int difficulty_level;      
    uint32_t random_seed;
    
    int required_score;
    int required_clues_solved;
    int required_treasure_items[10];
    int required_treasure_count;
    int final_location_id;     
    
    char save_filename[256];
    int auto_save_enabled;
    int session_id;
} World;

/* Core world management */
void world_init(World *w, GameMode mode, uint32_t seed);
int world_load_from_file(World *w, const char *filename);
int world_save_to_file(World *w, const char *filename);
void world_cleanup(World *w);

#endif /* WORLD_H */