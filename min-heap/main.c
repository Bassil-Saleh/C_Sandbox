#include <stdio.h>
#include <stdlib.h>

#include "heap.h"
#include "util.h"

int main(int argc, [[maybe_unused]] char* argv[argc+1]) {
    // char str[] = "Whoa!";
    // size_t str_len = sizeof(str) / sizeof(str[0]);
    // heap_node* test = init_heap_node(1, str, str_len);
    // if (!test) {
    //     return EXIT_FAILURE;
    // }
    // fprintf(stdout, "test.key = %zu\n", test->key);
    // if (test->msg) {
    //     fprintf(stdout, "test.msg = ");
    //     print_char_array(test->msg, test->msg_len, true);
    // }
    // fprintf(stdout, "test.msg_len = %zu\n", test->msg_len);
    // destroy_heap_node(test);
    // test = nullptr;

    min_heap heap = init_min_heap(4);
    if (!(heap.array)) {
        return EXIT_FAILURE;
    }

    char str1[] = "Whoa!";
    char str2[] = "There!";
    char str3[] = "Now!";
    size_t str1_len = sizeof(str1) / sizeof(str1[0]);
    size_t str2_len = sizeof(str2) / sizeof(str2[0]);
    size_t str3_len = sizeof(str3) / sizeof(str3[0]);

    heap.array[0] = init_heap_node(1, str1, str1_len);
    if (!(heap.array[0])) return EXIT_FAILURE;
    heap.size++;

    heap.array[1] = init_heap_node(2, str2, str2_len);
    if (!(heap.array[1])) return EXIT_FAILURE;
    heap.size++;

    heap.array[2] = init_heap_node(3, str3, str3_len);
    if (!(heap.array[2])) return EXIT_FAILURE;
    heap.size++;

    fprintf(stdout, "heap.capacity = %zu\n", heap.capacity);
    fprintf(stdout, "heap.size = %zu\n", heap.size);
    for (size_t i = 0; i < heap.size; ++i) {
        fprintf(stdout, "heap.array[%zu]->key = %zu\n", i, heap.array[i]->key);
        fprintf(stdout, "heap.array[%zu]->msg = ", i);
        print_char_array(heap.array[i]->msg, heap.array[i]->msg_len, true);
        fprintf(stdout, "heap.array[%zu]->msg_len = %zu\n", i, heap.array[i]->msg_len);
    }

    destroy_min_heap(&heap);

    return EXIT_SUCCESS;
}
