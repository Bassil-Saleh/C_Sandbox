#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void sieve_of_eratosthenes(size_t stop) {
    size_t n = stop + 1; // Array is zero-indexed
    unsigned char* A = malloc(n);
    if (!A) return;
    memset(A, 1, n);
    for (size_t i = 2; i < n; ++i) {
        if (A[i]) {
            for (size_t j = i*i; j < n; j += i) {
                A[j] = 0;
            }
        }
    }
    for (size_t i = 2; i < n; ++i) {
        if (A[i]) {
            printf("%zu\n", i);
        }
    }
    free(A);
}

int main(void) {
    sieve_of_eratosthenes(64);
    return EXIT_SUCCESS;
}
