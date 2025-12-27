#include "test.h"
#include "hashmap.h"
#include "hash.h"
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

void test_hashmap1(int argc, char* argv[argc+1]) {
    /* Insert strings into a hashmap in random order,
    ** then delete those strings in random order. */

    // I want the order of insertion and removal
    // to change each time this function is executed
    time_t seed = time(nullptr);
    srand(seed);

    size_t map_len = argc - 1;
    // indices represents the index of each argv string
    size_t* indices = malloc(map_len * sizeof(size_t));

    for (size_t i = 0; i < map_len; ++i) {
        indices[i] = i+1;
    }
    // Randomly shuffle the order of insertion
    for (size_t i = 0; i < map_len; ++i) {
        size_t src = rand() % map_len;
        size_t dst = rand() % map_len;
        size_t temp = indices[src];
        indices[src] = indices[dst];
        indices[dst] = temp;
    }
    fprintf(stdout, "Insertion order:\n");
    for (size_t i = 0; i < map_len; ++i) {
        fprintf(stdout, "%zu, ", indices[i]);
    }
    fprintf(stdout, "\n");
    hashmap map = init_hashmap(map_len);

    for (size_t i = 0; i < map_len; ++i) {
        node_data data = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        hashmap_insert(&map, data, polynomial_rolling_hash);
    }
    // Randomly shuffle the order of deletion
    for (size_t i = 0; i < map_len; ++i) {
        size_t src = rand() % map_len;
        size_t dst = rand() % map_len;
        size_t temp = indices[src];
        indices[src] = indices[dst];
        indices[dst] = temp;
    }
    fprintf(stdout, "Removal order:\n");
    for (size_t i = 0; i < map_len; ++i) {
        fprintf(stdout, "%zu, ", indices[i]);
    }
    fprintf(stdout, "\n");
    for (size_t i = 0; i < map_len; ++i) {
        node_data data = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        hashmap_remove(&map, data, polynomial_rolling_hash, node_data_matches);
    }

    destroy_hashmap(&map);

    free(indices);
}
