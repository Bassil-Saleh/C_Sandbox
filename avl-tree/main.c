#include <stdio.h>
#include <stdlib.h>

#include "tree.h"

int main(int argc, [[maybe_unused]] char* argv[argc+1]) {
    char str[] = "hi";
    size_t str_len = sizeof(str) / sizeof(str[0]);
    node_data* test = init_node_data(7, str, str_len);
    destroy_node_data(test);
    test = nullptr;

    return EXIT_SUCCESS;
}
