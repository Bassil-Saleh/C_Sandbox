#include <stdio.h>
#include <stdlib.h>

#include "node.h"
#include "hashmap.h"

int main(void) {
    char str[] = "Hi";
    char str_len = sizeof(str) / sizeof(str[0]);

    node_data data = {
        .str = str,
        .str_len = str_len,
    };
    hashmap_node* test = init_hashmap_node(data);
    destroy_hashmap_node(test);
    test = nullptr;

    // node_data* test = init_node_data(str, str_len);
    // destroy_node_data(test);
    // test = nullptr;

    return EXIT_SUCCESS;
}
