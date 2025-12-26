#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "node.h"
#include "hashmap.h"
#include "hash.h"

void test_hashmap1(void) {
    char A[] = "Hi";
    char B[] = "there";
    char C[] = "friend";

    size_t A_len = sizeof(A) / sizeof(A[0]);
    size_t B_len = sizeof(B) / sizeof(B[0]);
    size_t C_len = sizeof(C) / sizeof(C[0]);

    node_data data_A = {
        .str = A,
        .str_len = A_len,
    };
    node_data data_B = {
        .str = B,
        .str_len = B_len,
    };
    node_data data_C = {
        .str = C,
        .str_len = C_len,
    };

    size_t map_len = 4;
    hashmap map = init_hashmap(map_len);

    hashmap_insert(&map, data_A, polynomial_rolling_hash);
    hashmap_insert(&map, data_B, polynomial_rolling_hash);
    hashmap_insert(&map, data_C, polynomial_rolling_hash);

    hashmap_remove(&map, data_C, polynomial_rolling_hash, node_data_matches);
    hashmap_remove(&map, data_A, polynomial_rolling_hash, node_data_matches);
    hashmap_remove(&map, data_B, polynomial_rolling_hash, node_data_matches);

    free(map.array);
    map.array = nullptr;
    map.array_len = 0;
}

void test_hashmap2(int argc, char* argv[argc+1]) {
    size_t map_len = argc - 1;
    hashmap map = init_hashmap(map_len);
    for (size_t i = 1; i <= map_len; ++i) {
        node_data data = {
            .str = argv[i],
            .str_len = strlen(argv[i]) + 1, // +1 for null character
        };
        hashmap_insert(&map, data, polynomial_rolling_hash);
    }
    for (size_t i = 1; i <= map_len; ++i) {
        node_data data = {
            .str = argv[i],
            .str_len = strlen(argv[i]) + 1, // +1 for null character
        };
        hashmap_remove(&map, data, polynomial_rolling_hash, node_data_matches);
    }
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
    hashmap map = init_hashmap(map_len);

    for (size_t i = 0; i < map_len; ++i) {
        node_data data = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        hashmap_insert(&map, data, polynomial_rolling_hash);
    }

    // for (size_t i = 0; i < map_len; ++i) {
    //     fprintf(stdout, "%zu, ", indices[i]);
    // }
    // fprintf(stdout, "\n");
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
    // for (size_t i = 0; i < map_len; ++i) {
    //     fprintf(stdout, "%zu, ", indices[i]);
    // }
    // fprintf(stdout, "\n");

    free(indices);
    free(map.array);
    map.array = nullptr;
    map.array_len = 0;
}

int main(int argc, char* argv[argc+1]) {
    if (argc <= 1) {
        return EXIT_FAILURE;
    }
    test_hashmap3(argc, argv);


    return EXIT_SUCCESS;
}
