#include <stdio.h>
#include <stdlib.h>

#include "tree.h"

int main(int argc, [[maybe_unused]] char* argv[argc+1]) {
    char str[] = "hi";
    size_t str_len = sizeof(str) / sizeof(str[0]);
    size_t key = 7;
    node_data data = {
        .key = key,
        .name = str,
        .name_len = str_len,
    };
    avl_node* root = init_avl_node(data);
    destroy_avl_node(root);
    root = nullptr;

    return EXIT_SUCCESS;
}
