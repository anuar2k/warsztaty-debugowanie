#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

uint32_t first_set_bit(uint32_t n) {
    printf("before\n");
    for (uint32_t i = 31; i >= 0; i--) {
        if (n & (1U << i)) {
            return i + 1;
        }
    }
    printf("after\n");
    return 0;
}

int main(int argc, char *argv[]) {
    uint32_t n;
    if (sscanf(argv[1], "%" SCNu32, &n) != 1) {
        fprintf(stderr, "Usage: %s <number>\n", argv[0]);
        return 1;
    }
    uint32_t position = first_set_bit(n);
    if (position) {
        printf("The position of the first set bit in %u is: %u\n", n, position - 1);
    } else {
        printf("No set bits found in %u.\n", n);
    }
}
