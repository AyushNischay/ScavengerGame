# Scavenger Hunt Game - Modular Design Specification

## Architecture Overview

This design extends the MVP linear mode to support locations, items, inventory, and complex game flows while maintaining modularity and extensibility.

## Core Data Structures

### 1. Location System

```c
#define MAX_EXITS 6          // N, S, E, W, UP, DOWN
#define MAX_LOCATION_ITEMS 10
#define MAX_LOCATION_CLUES 5
#define MAX_LOCATIONS 100

typedef enum {
    EXIT_NORTH = 0, EXIT_SOUTH, EXIT_EAST, EXIT_WEST, EXIT_UP, EXIT_DOWN
} ExitDirection;

typedef struct {
    int destination_id;      // -1 if blocked/no exit
    int is_locked;          // requires key/condition
    int required_item_id;   // item needed to unlock (-1 if none)
    char *description;      // "wooden door", "iron gate"
} Exit;

typedef struct {
    int id;
    char *name;             // "Ancient Library"
    char *description;      // Long description for 'look'
    char *short_desc;       // Brief description for movement
    Exit exits[MAX_EXITS];
    int item_ids[MAX_LOCATION_ITEMS];    // Items present
    int item_count;
    int clue_ids[MAX_LOCATION_CLUES];    // Clues available here
    int clue_count;
    int discovered;         // 0/1 for fog-of-war
    int special_flags;      // Bitmask for special properties
} Location;
```

### 2. Item System

```c
#define MAX_ITEMS 200
#define MAX_ITEM_NAME 32
#define MAX_ITEM_DESC 128

typedef enum {
    ITEM_NORMAL = 0,
    ITEM_KEY,               // Unlocks doors/containers
    ITEM_CONSUMABLE,        // Single use (potion, scroll)
    ITEM_QUEST,             // Story/clue related
    ITEM_TOOL,              // Enables actions (lantern, rope)
    ITEM_TREASURE           // Victory condition items
} ItemType;

typedef struct {
    int id;
    char name[MAX_ITEM_NAME];
    char description[MAX_ITEM_DESC];
    ItemType type;
    int value;              // Points when collected/used
    int consumable;         // 1 = destroyed on use
    int combinable_with;    // Other item ID for crafting (-1 if none)
    int unlock_target;      // Door/container ID this key opens
    int hidden;             // Requires 'search' to find
} Item;
```

### 3. Enhanced Clue System

```c
#define MAX_CLUE_DEPENDENCIES 5
#define MAX_CLUE_REWARDS 3

typedef enum {
    CLUE_RIDDLE = 0,        // Traditional text riddle
    CLUE_OBSERVATION,       // Examine object/location
    CLUE_ITEM_COMBINATION,  // Combine items to solve
    CLUE_SEQUENCE,          // Order-dependent actions
    CLUE_CIPHER,            // Encoded message
    CLUE_MATH,              // Calculation required
    CLUE_MEMORY             // Recall previous information
} ClueType;

typedef enum {
    CLUE_STATE_LOCKED = 0,  // Dependencies not met
    CLUE_STATE_AVAILABLE,   // Can be attempted
    CLUE_STATE_ATTEMPTED,   // Player tried but failed
    CLUE_STATE_SOLVED       // Successfully completed
} ClueState;

typedef struct {
    int id;
    char *prompt;
    char **acceptable_answers;
    int answer_count;
    ClueType type;
    ClueState state;
    
    // Dependencies
    int required_items[MAX_CLUE_DEPENDENCIES];
    int required_item_count;
    int required_location_id;     // Must be at this location (-1 if any)
    int prerequisite_clues[MAX_CLUE_DEPENDENCIES];
    int prerequisite_count;
    
    // Rewards
    int reward_items[MAX_CLUE_REWARDS];
    int reward_item_count;
    int reward_points;
    int unlocks_location_id;      // Reveals new area (-1 if none)
    
    // Hint system
    char **hints;
    int hint_count;
    int hints_used;
    
    // Metadata
    int difficulty_level;         // 1-5 scale
    int time_limit;              // Seconds (0 = no limit)
    int max_attempts;            // -1 = unlimited
    int attempts_used;
} Clue;
```

### 4. Player & Inventory System

```c
#define MAX_INVENTORY 20
#define MAX_PLAYER_NAME 32

typedef struct {
    int item_id;
    int quantity;               // For stackable items
} InventorySlot;

typedef struct {
    char name[MAX_PLAYER_NAME];
    int current_location_id;
    InventorySlot inventory[MAX_INVENTORY];
    int inventory_count;
    
    // Statistics
    int score;
    int total_hints_used;
    int clues_solved;
    int locations_discovered;
    int items_collected;
    int moves_made;
    
    // Game state
    int health;                 // For hazard modes
    int energy;                 // For action costs
    int hint_tokens;            // Earned currency for hints
    
    // Time tracking
    int time_remaining;         // Global timer
    int turn_count;
    int start_time;             // For session duration
} Player;
```

### 5. Game State & World

```c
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
    // World data
    Location locations[MAX_LOCATIONS];
    int location_count;
    Item items[MAX_ITEMS];
    int item_count;
    Clue *clues;               // Dynamic array
    int clue_count;
    
    // Player
    Player player;
    
    // Game configuration
    GameMode mode;
    GameState state;
    int difficulty_level;      // 1-5
    uint32_t random_seed;
    
    // Victory conditions
    int required_score;
    int required_clues_solved;
    int required_treasure_items[10];
    int required_treasure_count;
    int final_location_id;     // Must reach this location
    
    // Session data
    char save_filename[256];
    int auto_save_enabled;
    int session_id;
} World;
```

## Module Breakdown

### 1. World Management (`world.h/c`)
- `world_init(World *w, GameMode mode, uint32_t seed)`
- `world_load_from_file(World *w, const char *filename)`
- `world_save_to_file(World *w, const char *filename)`
- `world_cleanup(World *w)`

### 2. Location Management (`location.h/c`)
- `location_get(World *w, int id)`
- `location_add_item(World *w, int loc_id, int item_id)`
- `location_remove_item(World *w, int loc_id, int item_id)`
- `location_get_exit(Location *loc, ExitDirection dir)`
- `location_is_exit_available(World *w, Location *loc, ExitDirection dir)`
- `location_discover(World *w, int loc_id)`

### 3. Item Management (`item.h/c`)
- `item_get(World *w, int id)`
- `item_can_combine(World *w, int item1_id, int item2_id)`
- `item_combine(World *w, int item1_id, int item2_id)`
- `item_use(World *w, int item_id, int target_id)`

### 4. Inventory System (`inventory.h/c`)
- `inventory_add(Player *p, int item_id, int quantity)`
- `inventory_remove(Player *p, int item_id, int quantity)`
- `inventory_has_item(Player *p, int item_id)`
- `inventory_get_count(Player *p, int item_id)`
- `inventory_is_full(Player *p)`

### 5. Movement System (`movement.h/c`)
- `movement_can_go(World *w, ExitDirection dir)`
- `movement_go(World *w, ExitDirection dir)`
- `movement_get_available_exits(World *w, int *exit_array)`

### 6. Enhanced Clue System (`clue_system.h/c`)
- `clue_system_get_available(World *w, int **clue_ids)`
- `clue_system_check_dependencies(World *w, Clue *clue)`
- `clue_system_attempt_solve(World *w, int clue_id, const char *answer)`
- `clue_system_apply_rewards(World *w, Clue *clue)`
- `clue_system_get_hint(World *w, int clue_id)`

### 7. Victory Conditions (`victory.h/c`)
- `victory_check(World *w)`
- `victory_set_conditions(World *w, int score, int clues, int *items, int location)`
- `victory_get_progress(World *w, float *percentage)`

### 8. Command Parser (`parser.h/c`)
- `parser_process(World *w, const char *input)`
- `parser_register_command(const char *name, CommandHandler handler)`
- `parser_get_suggestions(const char *partial, char **suggestions)`

## Game Flow Design

### Main Game Loop (Pseudocode)

```
MAIN_LOOP:
    WHILE world.state == GAME_STATE_PLAYING:
        // 1. Display current state
        CALL display_location(world.player.current_location_id)
        CALL display_available_clues(world)
        CALL display_inventory_summary(world.player)
        
        // 2. Get player input
        input = GET_USER_INPUT()
        
        // 3. Process command
        result = parser_process(world, input)
        
        // 4. Update world state
        IF result.type == RESULT_MOVEMENT:
            CALL movement_go(world, result.direction)
            CALL location_discover(world, world.player.current_location_id)
            INCREMENT world.player.moves_made
            
        ELSE IF result.type == RESULT_CLUE_ATTEMPT:
            points = clue_system_attempt_solve(world, result.clue_id, result.answer)
            IF points > 0:
                world.player.score += points
                CALL clue_system_apply_rewards(world, clue)
                
        ELSE IF result.type == RESULT_ITEM_ACTION:
            CALL handle_item_action(world, result.item_id, result.action)
            
        ELSE IF result.type == RESULT_HINT_REQUEST:
            hint = clue_system_get_hint(world, result.clue_id)
            DISPLAY hint
            world.player.hint_tokens -= get_hint_cost(result.clue_id)
            
        // 5. Check for state changes
        IF victory_check(world):
            world.state = GAME_STATE_VICTORY
            BREAK
            
        IF defeat_check(world):  // time up, health zero, etc.
            world.state = GAME_STATE_DEFEAT
            BREAK
            
        // 6. Process time/energy decay
        CALL update_timers(world)
        
        // 7. Random events (if enabled)
        IF random_events_enabled:
            CALL process_random_event(world)
            
        // 8. Auto-save (if enabled)
        IF world.auto_save_enabled AND world.player.turn_count % 10 == 0:
            CALL world_save_to_file(world, world.save_filename)
    
    // Game ended
    CALL display_final_score(world)
    CALL display_statistics(world)
```

### Command Processing Flow

```
COMMAND_PROCESS(world, input):
    tokens = TOKENIZE(input)
    command = tokens[0]
    
    SWITCH command:
        CASE "go", "move", "n", "s", "e", "w", "up", "down":
            direction = parse_direction(tokens)
            IF movement_can_go(world, direction):
                RETURN movement_result(direction)
            ELSE:
                DISPLAY "You can't go that way."
                
        CASE "look", "examine":
            IF tokens.count > 1:
                target = tokens[1]
                CALL examine_object(world, target)
            ELSE:
                CALL display_location_detailed(world.player.current_location_id)
                
        CASE "take", "get", "pick":
            item_name = JOIN(tokens[1:])
            item_id = find_item_by_name(world, item_name, world.player.current_location_id)
            IF item_id != -1 AND NOT inventory_is_full(world.player):
                CALL inventory_add(world.player, item_id, 1)
                CALL location_remove_item(world, world.player.current_location_id, item_id)
                DISPLAY "Taken."
                
        CASE "solve":
            clue_reference = tokens[1]  // "clue1" or current clue
            answer = JOIN(tokens[2:])
            clue_id = resolve_clue_reference(world, clue_reference)
            RETURN clue_attempt_result(clue_id, answer)
            
        CASE "use":
            item_name = tokens[1]
            target_name = JOIN(tokens[2:]) IF tokens.count > 2
            item_id = find_item_in_inventory(world.player, item_name)
            target_id = find_target(world, target_name)
            RETURN item_use_result(item_id, target_id)
            
        CASE "inventory", "inv":
            CALL display_inventory(world.player)
            
        CASE "hint":
            available_clues = clue_system_get_available(world)
            IF available_clues.count == 1:
                RETURN hint_result(available_clues[0])
            ELSE:
                DISPLAY "Which clue? Available: " + format_clue_list(available_clues)
                
        CASE "map":
            CALL display_map(world)
            
        CASE "score":
            CALL display_score_detailed(world)
            
        DEFAULT:
            DISPLAY "Unknown command. Type 'help' for available commands."
```

## Flowchart Representation

```
[START GAME]
      |
      v
[Initialize World]
      |
      v
[Display Location] <--+
      |               |
      v               |
[Show Available       |
 Clues & Items]       |
      |               |
      v               |
[Get User Input]      |
      |               |
      v               |
[Parse Command] ------+
      |               |
      v               |
[Execute Action]      |
      |               |
      v               |
[Update Game State]   |
      |               |
      v               |
[Check Victory] ------+
      |
      v
[Victory?] --No-------+
      |
     Yes
      v
[Display Final Score]
      |
      v
[END GAME]
```

## Implementation Priority

### Phase 1 (Extend MVP)
1. Add Location and Item structs
2. Implement basic movement system
3. Add inventory management
4. Extend clue system with dependencies

### Phase 2 (Core Features)
1. World loading from data files
2. Enhanced command parser
3. Victory condition system
4. Save/load functionality

### Phase 3 (Advanced Features)
1. Item combination system
2. Random event system
3. Multiple game modes
4. Procedural generation

This modular design provides a solid foundation that can be extended incrementally while maintaining clean separation of concerns and testability.