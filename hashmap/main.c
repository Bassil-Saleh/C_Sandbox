#include <stdio.h>
#include <stdlib.h>

#include "node.h"
#include "hashmap.h"
#include "hash.h"

int main(void) {
    char str[] = "Hi";
    size_t str_len = sizeof(str) / sizeof(str[0]);

    node_data data = {
        .str = str,
        .str_len = str_len,
    };

    size_t map_len = 4;
    hashmap map = init_hashmap(map_len);
    hashmap_insert(&map, data, polynomial_rolling_hash);

    node_data found = hashmap_get(&map, data, polynomial_rolling_hash, node_data_matches);
    fprintf(stdout, "found.str is at %p\n", found.str);
    if (found.str) {
        fprintf(stdout, "found.str = %s\n", found.str);
    }
    fprintf(stdout, "found.str_len = %zu\n", found.str_len);

    destroy_hashmap_node(map.array[0]);
    map.array[0] = nullptr;
    // found.str = nullptr;
    // found.str_len = 0;

    free(map.array);
    map.array = nullptr;
    map.array_len = 0;

    return EXIT_SUCCESS;
}
