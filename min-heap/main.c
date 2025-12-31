#include <stdio.h>
#include <stdlib.h>

#include "heap.h"
#include "util.h"

int main(int argc, [[maybe_unused]] char* argv[argc+1]) {
    char str[] = "Whoa!";
    size_t str_len = sizeof(str) / sizeof(str[0]);
    heap_node* test = init_heap_node(1, str, str_len);
    if (!test) {
        return EXIT_FAILURE;
    }
    fprintf(stdout, "test.key = %zu\n", test->key);
    if (test->msg) {
        fprintf(stdout, "test.msg = ");
        print_char_array(test->msg, test->msg_len, true);
    }
    fprintf(stdout, "test.msg_len = %zu\n", test->msg_len);
    destroy_heap_node(test);
    test = nullptr;
    return EXIT_SUCCESS;
}
