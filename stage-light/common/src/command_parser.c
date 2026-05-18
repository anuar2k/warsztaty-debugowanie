#include "command_parser.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

static void skip_spaces(const char **cursor) {
    while (**cursor && isspace((unsigned char) **cursor)) {
        ++*cursor;
    }
}

static bool parse_unsigned(const char **cursor, unsigned long max_value,
                           unsigned long *out) {
    skip_spaces(cursor);
    if (!isdigit((unsigned char) **cursor)) {
        return false;
    }

    errno = 0;
    char *end = NULL;
    unsigned long value = strtoul(*cursor, &end, 10);
    if (errno || end == *cursor || value > max_value) {
        return false;
    }

    *cursor = end;
    *out = value;
    return true;
}

static bool parse_end(const char *cursor) {
    skip_spaces(&cursor);
    return *cursor == '\0';
}

static bool parse_name(const char **cursor, char *name, size_t name_size) {
    skip_spaces(cursor);

    size_t len = 0;
    while (**cursor && !isspace((unsigned char) **cursor)) {
        if (len + 1 >= name_size) {
            return false;
        }
        name[len++] = **cursor;
        ++*cursor;
    }

    if (len == 0) {
        return false;
    }

    name[len] = '\0';
    return true;
}

bool command_parse(const char *text, parsed_command_t *out) {
    if (!text || !out) {
        return false;
    }

    *out = (parsed_command_t) { .type = COMMAND_INVALID };

    const char *cursor = text;
    char name[32];
    if (!parse_name(&cursor, name, sizeof(name))) {
        return false;
    }

    if (strcmp(name, "help") == 0) {
        if (!parse_end(cursor)) {
            return false;
        }
        out->type = COMMAND_HELP;
        return true;
    }

    if (strcmp(name, "list_sequence") == 0 || strcmp(name, "list") == 0) {
        if (!parse_end(cursor)) {
            return false;
        }
        out->type = COMMAND_LIST_SEQUENCE;
        return true;
    }

    if (strcmp(name, "run_sequence") == 0 || strcmp(name, "run") == 0) {
        if (!parse_end(cursor)) {
            return false;
        }
        out->type = COMMAND_RUN_SEQUENCE;
        return true;
    }

    if (strcmp(name, "clear_sequence") == 0 || strcmp(name, "clear") == 0) {
        if (!parse_end(cursor)) {
            return false;
        }
        out->type = COMMAND_CLEAR_SEQUENCE;
        return true;
    }

    if (strcmp(name, "exit") == 0 || strcmp(name, "quit") == 0) {
        if (!parse_end(cursor)) {
            return false;
        }
        out->type = COMMAND_EXIT;
        return true;
    }

    if (strcmp(name, "insert_step") == 0 || strcmp(name, "insert") == 0) {
        unsigned long index;
        unsigned long r;
        unsigned long g;
        unsigned long b;
        unsigned long delay_ms;

        if (!parse_unsigned(&cursor, SIZE_MAX, &index)
                || !parse_unsigned(&cursor, UINT8_MAX, &r)
                || !parse_unsigned(&cursor, UINT8_MAX, &g)
                || !parse_unsigned(&cursor, UINT8_MAX, &b)
                || !parse_unsigned(&cursor, UINT32_MAX, &delay_ms)
                || !parse_end(cursor)) {
            return false;
        }

        out->type = COMMAND_INSERT_STEP;
        out->args.insert_step.index = (size_t) index;
        out->args.insert_step.step = (light_step_t) {
            .r = (uint8_t) r,
            .g = (uint8_t) g,
            .b = (uint8_t) b,
            .delay_ms = (uint32_t) delay_ms,
        };
        return true;
    }

    if (strcmp(name, "delete_step") == 0 || strcmp(name, "delete") == 0) {
        unsigned long index;
        if (!parse_unsigned(&cursor, SIZE_MAX, &index) || !parse_end(cursor)) {
            return false;
        }

        out->type = COMMAND_DELETE_STEP;
        out->args.delete_step.index = (size_t) index;
        return true;
    }

    return false;
}

const char *command_type_name(command_type_t type) {
    switch (type) {
    case COMMAND_HELP:
        return "help";
    case COMMAND_LIST_SEQUENCE:
        return "list_sequence";
    case COMMAND_INSERT_STEP:
        return "insert_step";
    case COMMAND_DELETE_STEP:
        return "delete_step";
    case COMMAND_RUN_SEQUENCE:
        return "run_sequence";
    case COMMAND_CLEAR_SEQUENCE:
        return "clear_sequence";
    case COMMAND_EXIT:
        return "exit";
    case COMMAND_INVALID:
    default:
        return "invalid";
    }
}
