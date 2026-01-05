#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "heap.h"
#include "util.h"
#include "test.h"

int main(int argc, [[maybe_unused]] char* argv[argc+1]) {
    if (argc <= 1) {
        return EXIT_FAILURE;
    }
    // test_min_heap_1(argc, argv);
    // test_min_heap_2(argc, argv);
    // test_max_heap_1(argc, argv);
    test_max_heap_2(argc, argv);

    return EXIT_SUCCESS;
}
