#include <stdio.h>

size_t first_set_bit(size_t n) {
    printf("before\n");
    for (size_t i = 31; i >= 0; i--) {
        if (n & (1 << i)) {
            return i + 1;
        }
    }
    printf("after\n");
    return 0;
}

int main(int argc, char *argv[]) {
    size_t n;
    if (sscanf(argv[1], "%zu", &n) != 1) {
        fprintf(stderr, "Usage: %s <number>\n", argv[0]);
        return 1;
    }
    size_t position = first_set_bit(n);
    if (position) {
        printf("The position of the first set bit in %zu is: %zu\n", n, position - 1);
    } else {
        printf("No set bits found in %zu.\n", n);
    }
}
