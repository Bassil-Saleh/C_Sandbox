#include <stdio.h>
#include <stdlib.h>

#include "node.h"
#include "hashmap.h"
#include "hash.h"

int main(void) {
    char str[] = "Hi";
    char str_len = sizeof(str) / sizeof(str[0]);

    node_data data = {
        .str = str,
        .str_len = str_len,
    };

    size_t map_len = 4;
    hashmap map = init_hashmap(map_len);
    hashmap_insert(&map, data, polynomial_rolling_hash);
    destroy_hashmap_node(map.array[0]);
    map.array[0] = nullptr;

    free(map.array);
    map.array = nullptr;
    map.array_len = 0;

    // map.array[0] = init_hashmap_node(data);
    // destroy_hashmap_node(map.array[0]);
    // map.array[0] = nullptr;

    // free(map.array);
    // map.array = nullptr;
    // map.array_len = 0;

    // hashmap_node* test = init_hashmap_node(data);
    // destroy_hashmap_node(test);
    // test = nullptr;

    // node_data* test = init_node_data(str, str_len);
    // destroy_node_data(test);
    // test = nullptr;

    return EXIT_SUCCESS;
}
