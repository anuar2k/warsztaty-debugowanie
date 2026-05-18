#include <stdio.h>
#include <string.h>

#include "worker.h"
#include "platform.h"

void app(void) {
    printf("Running stage light controller\n");

    platform_led_initialize();

    worker_init();

    char command[256];
    while (worker_running()) {
        char *res = fgets(command, sizeof(command), stdin);
        if (res != NULL) {
            command[strcspn(command, "\r\n")] = '\0';
            worker_enqueue(command);
        }
        else {
            printf("Error reading command\n");
        }
    }
    worker_cleanup();
    printf("Worker has shut down, exiting\n");
}
