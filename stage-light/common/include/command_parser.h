#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum {
    COMMAND_INVALID = 0,
    COMMAND_HELP,
    COMMAND_LIST_SEQUENCE,
    COMMAND_INSERT_STEP,
    COMMAND_DELETE_STEP,
    COMMAND_RUN_SEQUENCE,
    COMMAND_CLEAR_SEQUENCE,
    COMMAND_EXIT,
} command_type_t;

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint32_t delay_ms;
} light_step_t;

typedef struct {
    command_type_t type;
    union {
        struct {
            size_t index;
            light_step_t step;
        } insert_step;
        struct {
            size_t index;
        } delete_step;
    } args;
} parsed_command_t;

bool command_parse(const char *text, parsed_command_t *out);
const char *command_type_name(command_type_t type);
