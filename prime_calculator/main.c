#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void sieve_of_eratosthenes(size_t stop) {
    if ((stop+1) < stop) {
        fprintf(stderr, "sieve_of_eratosthenes: overflow detected\n");
        return;
    }
    size_t n = stop + 1; // Array is zero-indexed
    unsigned char* A = malloc(n);
    if (!A) {
        fprintf(stderr, "sieve_of_eratosthenes: malloc() failed\n");
        return;
    }
    memset(A, 1, n);
    for (size_t i = 2; i < n; ++i) {
        if (A[i]) {
            size_t temp = i*i;
            if (i && (temp / i != i)) {
                fprintf(stderr, "sieve_of_eratosthenes: overflow detected while computing primes\n");
                free(A);
                return;
            }
            size_t j = i*i;
            while (j < n) {
                A[j] = 0;
                if ((j + i) < j) {
                    fprintf(stderr, "sieve_of_eratosthenes: overflow detected while computing primes\n");
                    free(A);
                    return;
                }
                j += i;
            }
            // for (size_t j = i*i; j < n; j += i) {
            //     A[j] = 0;
            // }
        }
    }
    for (size_t i = 2; i < n; ++i) {
        if (A[i]) {
            fprintf(stdout, "%zu\n", i);
        }
    }
    free(A);
}

size_t read_stop(char* str, size_t len) {
    size_t ret = 0;
    if (str) {
        for (size_t i = 0; i < len; ++i) {
            char c = str[i];
            if (!c) break;
            if (!isdigit(c)) {
                fprintf(stderr, "read_stop: str should only contain base-10 digits (0 to 9)\n");
                ret = 0;
                return ret;
            }
            size_t temp = ret * 10;
            if (ret && (temp / ret != 10)) {
                fprintf(stderr, "read_stop: overflow detected when converting str into a size_t value\n");
                ret = 0;
                return ret;
            }
            ret *= 10;
            temp = c - '0';
            if ((ret+temp) < ret) {
                fprintf(stderr, "read_stop: overflow detected when converting str into a size_t value\n");
                ret = 0;
                return ret;
            }
            ret += temp;
        }
    }
    return ret;
}

int main(int argc, char* argv[argc+1]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <stop>\n", argv[0]);
        fprintf(stderr, "Where <stop> is the highest number where the calculation should halt\n");
        return EXIT_FAILURE;
    }
    size_t n = read_stop(argv[1], strlen(argv[1]));
    if (!n) {
        fprintf(stderr, "main: <stop> must be an integer > 0\n");
        return EXIT_FAILURE;
    }
    sieve_of_eratosthenes(n);
    return EXIT_SUCCESS;
}
