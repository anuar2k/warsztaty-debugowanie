#include "sequence.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

#include <platform.h>

void sequence_init(light_sequence_t *seq) {
    if (!seq) {
        return;
    }
    seq->count = 0;
}

bool sequence_insert(light_sequence_t *seq, size_t index, light_step_t step) {
    if (!seq) {
        return false;
    }
    if (seq->count >= MAX_SEQUENCE_STEPS) {
        printf("Cannot insert step: sequence is full (%u steps)\n",
               (unsigned) MAX_SEQUENCE_STEPS);
        return false;
    }
    if (index > seq->count) {
        printf("Cannot insert step: index %u is out of range 0..%u\n",
               (unsigned) index, (unsigned) seq->count);
        return false;
    }

    for (size_t i = seq->count; i > index; --i) {
        seq->steps[i] = seq->steps[i - 1];
    }

    seq->steps[index] = step;
    ++seq->count;
    return true;
}

bool sequence_delete(light_sequence_t *seq, size_t index) {
    if (!seq) {
        return false;
    }
    if (index >= seq->count) {
        printf("Cannot delete step: index %u is out of range 0..%u\n",
               (unsigned) index,
               seq->count ? (unsigned) (seq->count - 1) : 0U);
        return false;
    }

    for (size_t i = index; i + 1 < seq->count; ++i) {
        seq->steps[i] = seq->steps[i + 1];
    }

    --seq->count;
    return true;
}

void sequence_clear(light_sequence_t *seq) {
    if (!seq) {
        return;
    }
    seq->count = 0;
}

void sequence_list(const light_sequence_t *seq) {
    if (!seq) {
        return;
    }

    printf("Configured sequence: %u step(s)\n", (unsigned) seq->count);
    for (size_t i = 0; i < seq->count; ++i) {
        const light_step_t *step = &seq->steps[i];
        printf("  [%u] r=%u g=%u b=%u delay=%" PRIu32 " ms\n",
               (unsigned) i,
               (unsigned) step->r,
               (unsigned) step->g,
               (unsigned) step->b,
               step->delay_ms);
    }
}

void sequence_run(const light_sequence_t *seq) {
    if (!seq) {
        return;
    }

    if (seq->count == 0) {
        printf("Cannot run sequence: no steps configured\n");
        return;
    }

    printf("Running sequence with %u step(s)\n", (unsigned) seq->count);
    for (size_t i = 0; i < seq->count; ++i) {
        const light_step_t *step = &seq->steps[i];
        printf("Step %u: r=%u g=%u b=%u delay=%" PRIu32 " ms\n",
               (unsigned) i,
               (unsigned) step->r,
               (unsigned) step->g,
               (unsigned) step->b,
               step->delay_ms);
        platform_set_led(step->r, step->g, step->b);
        platform_sleep_ms(step->delay_ms);
    }
}

size_t sequence_count(const light_sequence_t *seq) {
    return seq ? seq->count : 0;
}
