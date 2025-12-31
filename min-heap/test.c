#include "test.h"
#include "heap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void test_min_heap_1(int argc, char* argv[argc+1]) {
    if (argc <= 1) return;

    time_t seed = time(nullptr);
    srand(seed);

    min_heap heap = init_min_heap(1);

    size_t num_args = argc - 1;

    for (size_t i = 0; i < num_args; ++i) {
        heap_node new = {
            .key = rand() % 100,
            .msg = argv[i+1],
            .msg_len = strlen(argv[i+1]) + 1,
        };
        min_heap_insert(&heap, new);
    }

    for (size_t i = 0; i < heap.size; ++i) {
        fprintf(stdout, "heap.array[%zu]->key = %zu\n", i, heap.array[i]->key);
    }

    destroy_min_heap(&heap);
}
