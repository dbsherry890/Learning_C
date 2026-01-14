/*
 * Overview: This short tutorial shows how C programs manage memory manually.
 * It demonstrates stack vs heap, using malloc/calloc/realloc/free, and the
 * importance of checking for allocation failure and avoiding leaks.
 */

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int stack_value = 42; // Stack memory: automatic storage, freed on return.

    size_t n = 3;
    int *arr = malloc(n * sizeof(*arr)); // Heap memory: must be freed.
    if (!arr) {
        perror("malloc failed");
        return 1;
    }

    // Initialize heap memory manually.
    for (size_t i = 0; i < n; i++) {
        arr[i] = (int)(i + 1);
    }

    // Grow the allocation with realloc (may move memory).
    size_t new_n = 5;
    int *grown = realloc(arr, new_n * sizeof(*arr));
    if (!grown) {
        free(arr); // Avoid leak if realloc fails.
        perror("realloc failed");
        return 1;
    }
    arr = grown;

    // calloc returns zero-initialized memory.
    int *zeros = calloc(2, sizeof(*zeros));
    if (!zeros) {
        free(arr);
        perror("calloc failed");
        return 1;
    }

    printf("stack=%d heap[0]=%d zeros[0]=%d\n", stack_value, arr[0], zeros[0]);

    // Always free heap allocations exactly once.
    free(zeros);
    free(arr);

    return 0;
}
