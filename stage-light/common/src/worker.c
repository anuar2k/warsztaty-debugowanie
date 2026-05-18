#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <platform.h>

#include "command_parser.h"
#include "sequence.h"
#include "worker.h"

#define QUEUE_SIZE 16
#define COMMAND_TEXT_SIZE 32

typedef struct {
    char command[COMMAND_TEXT_SIZE];
    int64_t timestamp;
    uint32_t sequence_no;
} enqueued_command_t;

static bool is_worker_running = false;

static platform_semaphore_t queue_slots_sem;
static platform_semaphore_t queue_items_sem;
static size_t queue_head = 0;
static size_t queue_tail = 0;
static uint32_t next_sequence_no = 1;
static enqueued_command_t *command_queue[QUEUE_SIZE];
static light_sequence_t light_sequence;

static void print_help(void) {
    printf("Available commands:\n");
    printf("  help\n");
    printf("  insert_step <index> <r> <g> <b> <delay_ms>\n");
    printf("  delete_step <index>\n");
    printf("  list_sequence\n");
    printf("  clear_sequence\n");
    printf("  run_sequence\n");
    printf("  exit\n");
    printf("\nAliases: insert, delete, list, clear, run, quit\n");
}

static void execute_command(const parsed_command_t *parsed) {
    switch (parsed->type) {
    case COMMAND_HELP:
        print_help();
        break;

    case COMMAND_LIST_SEQUENCE:
        sequence_list(&light_sequence);
        break;

    case COMMAND_INSERT_STEP: {
        const size_t index = parsed->args.insert_step.index;
        const light_step_t step = parsed->args.insert_step.step;
        if (sequence_insert(&light_sequence, index, step)) {
            printf("Inserted step at index %u\n", (unsigned) index);
        }
        break;
    }

    case COMMAND_DELETE_STEP: {
        const size_t index = parsed->args.delete_step.index;
        if (sequence_delete(&light_sequence, index)) {
            printf("Deleted step at index %u\n", (unsigned) index);
        }
        break;
    }

    case COMMAND_RUN_SEQUENCE:
        sequence_run(&light_sequence);
        break;

    case COMMAND_CLEAR_SEQUENCE:
        sequence_clear(&light_sequence);
        printf("Sequence cleared\n");
        break;

    case COMMAND_EXIT:
        printf("Exit command received, shutting down worker\n");
        is_worker_running = false;
        break;

    case COMMAND_INVALID:
    default:
        printf("Invalid command. Type 'help' to see available commands.\n");
        break;
    }
}

static void worker_thread_inner(void) {
    sequence_init(&light_sequence);
    print_help();

    while (is_worker_running) {
        platform_semaphore_wait(queue_items_sem);
        enqueued_command_t *cmd = command_queue[queue_head];
        command_queue[queue_head] = NULL;
        queue_head = (queue_head + 1) % QUEUE_SIZE;
        platform_semaphore_signal(queue_slots_sem);

        if (!cmd) {
            continue;
        }

        int64_t now = platform_time_now();
        int64_t latency = now - cmd->timestamp;
        printf("\nCommand #%" PRIu32 ": '%s' received at %" PRId64
               " ms (latency: %" PRId64 " ms)\n",
               cmd->sequence_no, cmd->command, cmd->timestamp, latency);

        parsed_command_t parsed;
        if (!command_parse(cmd->command, &parsed)) {
            parsed.type = COMMAND_INVALID;
        }
        execute_command(&parsed);
    }
}

static void worker_thread_function(void) {
    worker_thread_inner();
    is_worker_running = false;
}

void worker_init(void) {
    queue_slots_sem = platform_semaphore_create(QUEUE_SIZE);
    queue_items_sem = platform_semaphore_create(0);
    queue_head = 0;
    queue_tail = 0;
    next_sequence_no = 1;
    for (size_t i = 0; i < QUEUE_SIZE; ++i) {
        command_queue[i] = NULL;
    }

    if (!queue_slots_sem || !queue_items_sem) {
        printf("Failed to create worker queue semaphores\n");
        if (queue_slots_sem) {
            platform_semaphore_destroy(queue_slots_sem);
            queue_slots_sem = NULL;
        }
        if (queue_items_sem) {
            platform_semaphore_destroy(queue_items_sem);
            queue_items_sem = NULL;
        }
        return;
    }

    is_worker_running = true;
    platform_run_in_thread(worker_thread_function);
}

void worker_cleanup(void) {
    if (queue_slots_sem) {
        platform_semaphore_destroy(queue_slots_sem);
        queue_slots_sem = NULL;
    }
    if (queue_items_sem) {
        platform_semaphore_destroy(queue_items_sem);
        queue_items_sem = NULL;
    }
}

void worker_enqueue(const char *command) {
    if (!is_worker_running) {
        printf("Worker is not running, cannot enqueue command\n");
        return;
    }

    enqueued_command_t *cmd = malloc(sizeof(*cmd));
    cmd->timestamp = platform_time_now();
    cmd->sequence_no = next_sequence_no++;
    strcpy(cmd->command, command);

    platform_semaphore_wait(queue_slots_sem);
    command_queue[queue_tail] = cmd;
    queue_tail = (queue_tail + 1) % QUEUE_SIZE;
    platform_semaphore_signal(queue_items_sem);
}

bool worker_running(void) {
    return is_worker_running;
}
