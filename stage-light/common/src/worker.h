#pragma once

#include <stdbool.h>
#include <stdint.h>

void worker_init(void);
void worker_cleanup(void);
void worker_enqueue(const char *command);
bool worker_running(void);
