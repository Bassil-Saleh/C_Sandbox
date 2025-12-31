#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "heap.h"
#include "util.h"

void test_min_heap_1(int argc, char* argv[argc+1]) {
    if (argc <= 1) return;

    min_heap heap = init_min_heap(1);

    size_t num_args = argc - 1;

    for (size_t i = 0; i < num_args; ++i) {
        heap_node new = {
            .key = i+1,
            .msg = argv[i+1],
            .msg_len = strlen(argv[i+1]) + 1,
        };
        min_heap_insert(&heap, new);
    }

    destroy_min_heap(&heap);
}

int main(int argc, [[maybe_unused]] char* argv[argc+1]) {
    if (argc <= 1) {
        return EXIT_FAILURE;
    }
    test_min_heap_1(argc, argv);

    return EXIT_SUCCESS;
}
