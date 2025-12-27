#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "node.h"
#include "hashmap.h"
#include "hash.h"

void test_hashmap1(int argc, char* argv[argc+1]) {
    size_t map_len = argc - 1;
    size_t* indices = malloc(map_len * sizeof(size_t));

    for (size_t i = 0; i < map_len; ++i) {
        indices[i] = i+1;
    }
    hashmap map = init_hashmap(map_len);

    for (size_t i = 0; i < map_len; ++i) {
        node_data data = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        hashmap_insert(&map, data, polynomial_rolling_hash);
    }

    for (size_t i = 0; i < map_len; ++i) {
        size_t src = rand() % map_len;
        size_t dst = rand() % map_len;
        size_t temp = indices[src];
        indices[src] = indices[dst];
        indices[dst] = temp;
    }
    for (size_t i = 0; i < map_len; ++i) {
        node_data data = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        hashmap_remove(&map, data, polynomial_rolling_hash, node_data_matches);
    }

    free(indices);
    free(map.array);
    map.array = nullptr;
    map.array_len = 0;
}

void test_hashmap2(int argc, char* argv[argc+1]) {
    size_t map_len = argc - 1;
    size_t* indices = malloc(map_len * sizeof(size_t));

    for (size_t i = 0; i < map_len; ++i) {
        indices[i] = i+1;
    }
    for (size_t i = 0; i < map_len; ++i) {
        size_t src = rand() % map_len;
        size_t dst = rand() % map_len;
        size_t temp = indices[src];
        indices[src] = indices[dst];
        indices[dst] = temp;
    }
    hashmap map = init_hashmap(map_len);

    for (size_t i = 0; i < map_len; ++i) {
        node_data data = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        hashmap_insert(&map, data, polynomial_rolling_hash);
    }

    for (size_t i = 0; i < map_len; ++i) {
        size_t src = rand() % map_len;
        size_t dst = rand() % map_len;
        size_t temp = indices[src];
        indices[src] = indices[dst];
        indices[dst] = temp;
    }
    for (size_t i = 0; i < map_len; ++i) {
        node_data data = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        hashmap_remove(&map, data, polynomial_rolling_hash, node_data_matches);
    }

    free(indices);
    free(map.array);
    map.array = nullptr;
    map.array_len = 0;
}

void test_hashmap3(int argc, char* argv[argc+1]) {
    size_t map_len = argc - 1;
    size_t* indices = malloc(map_len * sizeof(size_t));

    for (size_t i = 0; i < map_len; ++i) {
        indices[i] = i+1;
    }
    for (size_t i = 0; i < map_len; ++i) {
        size_t src = rand() % map_len;
        size_t dst = rand() % map_len;
        size_t temp = indices[src];
        indices[src] = indices[dst];
        indices[dst] = temp;
    }
    hashmap map = init_hashmap(map_len);

    for (size_t i = 0; i < map_len; ++i) {
        node_data data = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        hashmap_insert(&map, data, polynomial_rolling_hash);
    }

    destroy_hashmap(&map);

    free(indices);
}

void test_hashmap4(int argc, char* argv[argc+1]) {
    time_t seed = time(NULL);
    srand(seed);

    size_t map_len = argc - 1;
    size_t* indices = malloc(map_len * sizeof(size_t));

    for (size_t i = 0; i < map_len; ++i) {
        indices[i] = i+1;
    }
    for (size_t i = 0; i < map_len; ++i) {
        size_t src = rand() % map_len;
        size_t dst = rand() % map_len;
        size_t temp = indices[src];
        indices[src] = indices[dst];
        indices[dst] = temp;
    }
    // fprintf(stdout, "Insertion order:\n");
    // for (size_t i = 0; i < map_len; ++i) {
    //     fprintf(stdout, "%zu, ", indices[i]);
    // }
    // fprintf(stdout, "\n");
    hashmap map = init_hashmap(map_len);

    for (size_t i = 0; i < map_len; ++i) {
        node_data data = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        hashmap_insert(&map, data, polynomial_rolling_hash);
    }
    for (size_t i = 0; i < map_len; ++i) {
        size_t src = rand() % map_len;
        size_t dst = rand() % map_len;
        size_t temp = indices[src];
        indices[src] = indices[dst];
        indices[dst] = temp;
    }
    // fprintf(stdout, "Deletion order:\n");
    // for (size_t i = 0; i < map_len; ++i) {
    //     fprintf(stdout, "%zu, ", indices[i]);
    // }
    // fprintf(stdout, "\n");
    for (size_t i = 0; i < map_len; ++i) {
        node_data data = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        node_data found = hashmap_get(&map, data, polynomial_rolling_hash, node_data_matches);
        if (found.str) {
            fprintf(stdout, "found.str = %s\n", found.str);
            fprintf(stdout, "found.str_len = %zu\n", found.str_len);
        }
    }

    destroy_hashmap(&map);

    free(indices);
}

int main(int argc, char* argv[argc+1]) {
    if (argc <= 1) {
        return EXIT_FAILURE;
    }
    test_hashmap4(argc, argv);


    return EXIT_SUCCESS;
}
