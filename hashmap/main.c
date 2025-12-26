#include <stdio.h>
#include <stdlib.h>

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

int main(void) {
    test_hashmap1();

    return EXIT_SUCCESS;
}
