#pragma once

#include <stdbool.h>
#include <stddef.h>

#include "command_parser.h"

#define MAX_SEQUENCE_STEPS 16

typedef struct {
    light_step_t steps[MAX_SEQUENCE_STEPS];
    size_t count;
} light_sequence_t;

void sequence_init(light_sequence_t *seq);
bool sequence_insert(light_sequence_t *seq, size_t index, light_step_t step);
bool sequence_delete(light_sequence_t *seq, size_t index);
void sequence_clear(light_sequence_t *seq);
void sequence_list(const light_sequence_t *seq);
void sequence_run(const light_sequence_t *seq);
size_t sequence_count(const light_sequence_t *seq);
