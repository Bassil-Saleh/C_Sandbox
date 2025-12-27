#include "util.h"
#include <stdio.h>

void print_char_array(char* array, size_t len) {
    /* When you aren't sure if <array> is null-terminated */
    for (size_t i = 0; i < len; ++i) {
        fprintf(stdout, "%c", array[i]);
    }
    fprintf(stdout, "\n");
}
