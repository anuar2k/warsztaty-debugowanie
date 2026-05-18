#include <platform.h>

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

#include "led_strip.h"
#include "sdkconfig.h"
#include "esp_timer.h"

#define PLATFORM_WORKER_STACK_SIZE 4096
#define PLATFORM_WORKER_PRIORITY   5

static led_strip_handle_t led_strip;

static StaticTask_t worker_task_buffer;
static StackType_t worker_task_stack[PLATFORM_WORKER_STACK_SIZE];
static bool worker_task_started;

void platform_led_initialize(void) {
    led_strip_config_t strip_config = {
        .strip_gpio_num = 8,
        .max_leds = 1,
    };

    led_strip_rmt_config_t rmt_config = {
        .resolution_hz = 10 * 1000 * 1000,
        .flags.with_dma = false,
    };
    led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip);
    led_strip_clear(led_strip);
}

void platform_set_led(uint8_t r, uint8_t g, uint8_t b) {
    led_strip_set_pixel(led_strip, 0, r, g, b);
    led_strip_refresh(led_strip);
}

void platform_sleep_ms(uint32_t ms) {
    vTaskDelay(pdMS_TO_TICKS(ms));
}

int64_t platform_time_now(void) {
    return esp_timer_get_time() / 1000;
}

static void worker_task_entry(void *arg) {
    platform_thread_func_t *func = arg;

    func();

    /*
     * The platform_thread_func_t API has no join/return reporting mechanism.
     * Delete this FreeRTOS task when the user function returns.
     */
    vTaskDelete(NULL);
}

void platform_run_in_thread(platform_thread_func_t *func) {
    if (!func) {
        return;
    }

    if (worker_task_started) {
        printf("Error: platform_run_in_thread() may only be called once\n");
        return;
    }

    worker_task_started = true;

    TaskHandle_t task = xTaskCreateStatic(
            worker_task_entry,
            "platform_worker",
            PLATFORM_WORKER_STACK_SIZE,
            func,
            PLATFORM_WORKER_PRIORITY,
            worker_task_stack,
            &worker_task_buffer);

    if (!task) {
        worker_task_started = false;
        printf("Error: Failed to create worker task\n");
    }
}

platform_semaphore_t platform_semaphore_create(int initial_count) {
    if (initial_count < 0) {
        return NULL;
    }

    SemaphoreHandle_t sem = xSemaphoreCreateCounting(
            INT32_MAX, initial_count);

    return (platform_semaphore_t) sem;
}

void platform_semaphore_wait(platform_semaphore_t sem) {
    if (!sem) {
        return;
    }

    xSemaphoreTake((SemaphoreHandle_t) sem, portMAX_DELAY);
}

void platform_semaphore_signal(platform_semaphore_t sem) {
    if (!sem) {
        return;
    }

    xSemaphoreGive((SemaphoreHandle_t) sem);
}

void platform_semaphore_destroy(platform_semaphore_t sem) {
    if (!sem) {
        return;
    }

    vSemaphoreDelete((SemaphoreHandle_t) sem);
}
