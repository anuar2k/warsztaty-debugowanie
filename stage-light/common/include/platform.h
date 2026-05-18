#pragma once

#include <stdint.h>

typedef void platform_thread_func_t(void);

void platform_led_initialize(void);
void platform_set_led(uint8_t r, uint8_t g, uint8_t b);
void platform_sleep_ms(uint32_t ms);
int64_t platform_time_now(void);

void platform_run_in_thread(platform_thread_func_t *func);

typedef void *platform_semaphore_t;
platform_semaphore_t platform_semaphore_create(int initial_count);
void platform_semaphore_wait(platform_semaphore_t sem);
void platform_semaphore_signal(platform_semaphore_t sem);
void platform_semaphore_destroy(platform_semaphore_t sem);
