#include <platform.h>

#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

void platform_led_initialize(void) {
    /* No-op on Linux, but required by the common API. */
}

void platform_set_led(uint8_t r, uint8_t g, uint8_t b) {
    printf("LED: r=%u g=%u b=%u\n", r, g, b);
}

void platform_sleep_ms(uint32_t ms) {
    struct timespec req;
    req.tv_sec = ms / 1000;
    req.tv_nsec = (long) (ms % 1000) * 1000000L;

    while (nanosleep(&req, &req) == -1 && errno == EINTR) {
        /* Retry with remaining time. */
    }
}

int64_t platform_time_now(void) {
    struct timespec ts;

    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) {
        return -1;
    }

    return (int64_t) ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

static void *thread_entry(void *arg) {
    platform_thread_func_t *func = arg;
    func();
    return NULL;
}

void platform_run_in_thread(platform_thread_func_t *func) {
    pthread_t thread;

    if (pthread_create(&thread, NULL, thread_entry, func) != 0) {
        perror("pthread_create");
        return;
    }

    if (pthread_detach(thread) != 0) {
        perror("pthread_detach");
    }
}

platform_semaphore_t platform_semaphore_create(int initial_count) {
    sem_t *sem = malloc(sizeof(*sem));
    if (!sem) {
        return NULL;
    }

    if (sem_init(sem, 0, (unsigned int) initial_count) != 0) {
        free(sem);
        return NULL;
    }

    return sem;
}

void platform_semaphore_wait(platform_semaphore_t sem) {
    sem_t *native_sem = sem;

    while (sem_wait(native_sem) == -1 && errno == EINTR) {
        /* Retry if interrupted by signal. */
    }
}

void platform_semaphore_signal(platform_semaphore_t sem) {
    sem_t *native_sem = sem;

    if (sem_post(native_sem) != 0) {
        perror("sem_post");
    }
}

void platform_semaphore_destroy(platform_semaphore_t sem) {
    sem_t *native_sem = sem;

    if (!native_sem) {
        return;
    }

    if (sem_destroy(native_sem) != 0) {
        perror("sem_destroy");
    }

    free(native_sem);
}
