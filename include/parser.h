#ifndef PARSER_H
#define PARSER_H

#include "world.h"

#define MAX_TOKENS 10
#define MAX_TOKEN_LENGTH 64
#define MAX_SUGGESTIONS 20

typedef enum {
    RESULT_SUCCESS = 0,
    RESULT_MOVEMENT,
    RESULT_CLUE_ATTEMPT,
    RESULT_ITEM_ACTION,
    RESULT_HINT_REQUEST,
    RESULT_DISPLAY,
    RESULT_GAME_CONTROL,
    RESULT_ERROR,
    RESULT_UNKNOWN_COMMAND
} CommandResultType;

typedef struct {
    CommandResultType type;
    union {
        struct {
            ExitDirection direction;
        } movement;
        struct {
            int clue_id;
            char *answer;
        } clue_attempt;
        struct {
            int item_id;
            int target_id;
            int action_type;  // take, use, examine, etc.
        } item_action;
        struct {
            int clue_id;
        } hint_request;
        struct {
            int display_type; // inventory, map, score, etc.
        } display;
        struct {
            int control_type; // save, load, quit, etc.
        } game_control;
        struct {
            char *message;
        } error;
    } data;
} CommandResult;

typedef struct {
    char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH];
    int count;
} TokenList;

/* Command processing */
CommandResult parser_process(World *w, const char *input);
TokenList parser_tokenize(const char *input);
CommandResult parser_execute_command(World *w, TokenList *tokens);

/* Command handlers */
CommandResult parser_handle_movement(World *w, TokenList *tokens);
CommandResult parser_handle_clue(World *w, TokenList *tokens);
CommandResult parser_handle_item(World *w, TokenList *tokens);
CommandResult parser_handle_hint(World *w, TokenList *tokens);
CommandResult parser_handle_display(World *w, TokenList *tokens);
CommandResult parser_handle_game_control(World *w, TokenList *tokens);

/* Helper functions */
int parser_get_suggestions(const char *partial, char **suggestions, int max_suggestions);
const char *parser_normalize_command(const char *command);
int parser_match_item_name(World *w, const char *name, int location_id);
int parser_match_clue_reference(World *w, const char *reference);

/* Display functions */
void parser_display_help(void);
void parser_display_commands(void);
void parser_display_error(const char *message);

#endif /* PARSER_H */