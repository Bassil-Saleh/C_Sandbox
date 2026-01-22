#include "test.h"
#include "hashmap.h"
#include "hash.h"
#include "node.h"
#include "util.h"
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

void shuffle(size_t* array, size_t len, bool verbose) {
    /* Swap each element in <array> with another,
    ** randomly chosen element in <array>.
    **
    ** If verbose is true, print the values 
    ** in <array> before and after shuffling. */
    if (verbose) {
        fprintf(stdout, "Before shuffling:\n");
        for (size_t i = 0; i < len; ++i) {
            fprintf(stdout, "%zu, ", array[i]);
        }
        fprintf(stdout, "\n");
    }
    for (size_t i = 0; i < len; ++i) {
        size_t src = rand() % len;
        size_t dst = rand() % len;
        size_t temp = array[src];
        array[src] = array[dst];
        array[dst] = temp;
    }
    if (verbose) {
        fprintf(stdout, "After shuffling:\n");
        for (size_t i = 0; i < len; ++i) {
            fprintf(stdout, "%zu, ", array[i]);
        }
        fprintf(stdout, "\n");
    }
}

void test_hashmap1(int argc, char* argv[argc+1], bool verbose) {
    /* Insert strings into a hashmap in random order,
    ** then delete those strings in random order. */

    fprintf(stdout, "In test_hashmap1...\n");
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
    if (verbose) {
        fprintf(stdout, "Insertion order:\n");
        shuffle(indices, map_len, true);
    } else {
        shuffle(indices, map_len, false);
    }

    hashmap map = init_hashmap(map_len);

    for (size_t i = 0; i < map_len; ++i) {
        node_data data = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        hashmap_insert(&map, data, polynomial_rolling_hash, node_data_matches);
    }
    // Randomly shuffle the order of deletion
    if (verbose) {
        fprintf(stdout, "Removal order:\n");
        shuffle(indices, map_len, true);
    } else {
        shuffle(indices, map_len, false);
    }

    for (size_t i = 0; i < map_len; ++i) {
        node_data data = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        hashmap_remove(&map, data, polynomial_rolling_hash, node_data_matches);
    }

    destroy_hashmap(&map);

    free(indices);
    fprintf(stdout, "test_hashmap1 done\n");
}

void test_hashmap2(int argc, char* argv[argc+1], bool verbose) {
    /* Insert strings into a hashmap in random order,
    ** then retrieve those strings in random order,
    ** then delete those strings in random order. */

    fprintf(stdout, "In test_hashmap2...\n");
    // To compare the # of inserted items with the # of retrieved items
    size_t num_inserted  = 0;
    size_t num_retrieved = 0;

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
    if (verbose) {
        fprintf(stdout, "Insertion order:\n");
        shuffle(indices, map_len, true);
    } else {
        shuffle(indices, map_len, false);
    }

    hashmap map = init_hashmap(map_len);

    for (size_t i = 0; i < map_len; ++i) {
        node_data data = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        hashmap_insert(&map, data, polynomial_rolling_hash, node_data_matches);
        num_inserted++;
    }

    // Randomly shuffle the order of retrieval
    if (verbose) {
        fprintf(stdout, "Retrieval order:\n");
        shuffle(indices, map_len, true);
    } else {
        shuffle(indices, map_len, false);
    }
    for (size_t i = 0; i < map_len; ++i) {
        node_data query = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        node_data found = hashmap_get(&map, query, polynomial_rolling_hash, node_data_matches);
        if (found.str && found.str_len) {
            num_retrieved++;
            if (verbose) {
                fprintf(stdout, "found.str = ");
                print_char_array(found.str, found.str_len, true);
                fprintf(stdout, "found.str_len = %zu\n", found.str_len);
            }
        }
    }

    // Randomly shuffle the order of deletion
    if (verbose) {
        fprintf(stdout, "Removal order:\n");
        shuffle(indices, map_len, true);
    } else {
        shuffle(indices, map_len, false);
    }

    for (size_t i = 0; i < map_len; ++i) {
        node_data data = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        hashmap_remove(&map, data, polynomial_rolling_hash, node_data_matches);
    }

    destroy_hashmap(&map);

    free(indices);

    fprintf(stdout, "# of inserted  items: %zu\n", num_inserted);
    fprintf(stdout, "# of retrieved items: %zu\n", num_retrieved);
    fprintf(stdout, "test_hashmap2 done\n");
}

void test_hashmap3(int argc, char* argv[argc+1], size_t map_len, bool verbose) {
    /* Insert strings into a hashmap in random order,
    ** then retrieve those strings in random order,
    ** then delete those strings in random order.
    **
    ** This time, explicitly specify the hashmap's length. */

    fprintf(stdout, "In test_hashmap3...\n");
    // To compare the # of inserted items with the # of retrieved items
    size_t num_items = argc - 1;
    size_t num_inserted  = 0;
    size_t num_retrieved = 0;

    // I want the order of insertion and removal
    // to change each time this function is executed
    time_t seed = time(nullptr);
    srand(seed);

    // indices represents the index of each argv string
    size_t* indices = malloc(num_items * sizeof(size_t));

    for (size_t i = 0; i < num_items; ++i) {
        indices[i] = i+1;
    }
    // Randomly shuffle the order of insertion
    if (verbose) {
        fprintf(stdout, "Insertion order:\n");
        shuffle(indices, num_items, true);
    } else {
        shuffle(indices, num_items, false);
    }

    hashmap map = init_hashmap(map_len);

    for (size_t i = 0; i < num_items; ++i) {
        node_data data = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        hashmap_insert(&map, data, polynomial_rolling_hash, node_data_matches);
        num_inserted++;
    }

    // Randomly shuffle the order of retrieval
    if (verbose) {
        fprintf(stdout, "Retrieval order:\n");
        shuffle(indices, num_items, true);
    } else {
        shuffle(indices, num_items, false);
    }
    for (size_t i = 0; i < num_items; ++i) {
        node_data query = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        node_data found = hashmap_get(&map, query, polynomial_rolling_hash, node_data_matches);
        if (found.str && found.str_len) {
            num_retrieved++;
            if (verbose) {
                fprintf(stdout, "found.str = ");
                print_char_array(found.str, found.str_len, true);
                fprintf(stdout, "found.str_len = %zu\n", found.str_len);
            }
        }
    }

    // Randomly shuffle the order of deletion
    if (verbose) {
        fprintf(stdout, "Removal order:\n");
        shuffle(indices, num_items, true);
    } else {
        shuffle(indices, num_items, false);
    }

    for (size_t i = 0; i < num_items; ++i) {
        node_data data = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        hashmap_remove(&map, data, polynomial_rolling_hash, node_data_matches);
    }

    destroy_hashmap(&map);

    free(indices);

    fprintf(stdout, "# of inserted  items: %zu\n", num_inserted);
    fprintf(stdout, "# of retrieved items: %zu\n", num_retrieved);
    fprintf(stdout, "test_hashmap3 done\n");
}

void test_hashmap4(int argc, char* argv[argc+1], size_t map_len, bool verbose) {
    /* Insert strings into a hashmap in random order,
    ** then retrieve those strings in random order,
    ** then delete those strings in random order.
    **
    ** This time, explicitly specify the hashmap's length
    ** and print the contents of the hashmap after insertion. */

    fprintf(stdout, "In test_hashmap4...\n");
    // To compare the # of inserted items with the # of retrieved items
    size_t num_items = argc - 1;
    size_t num_inserted  = 0;
    size_t num_retrieved = 0;

    // I want the order of insertion and removal
    // to change each time this function is executed
    time_t seed = time(nullptr);
    srand(seed);

    // indices represents the index of each argv string
    size_t* indices = malloc(num_items * sizeof(size_t));

    for (size_t i = 0; i < num_items; ++i) {
        indices[i] = i+1;
    }
    // Randomly shuffle the order of insertion
    if (verbose) {
        fprintf(stdout, "Insertion order:\n");
        shuffle(indices, num_items, true);
    } else {
        shuffle(indices, num_items, false);
    }

    hashmap map = init_hashmap(map_len);

    for (size_t i = 0; i < num_items; ++i) {
        node_data data = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        hashmap_insert(&map, data, polynomial_rolling_hash, node_data_matches);
        num_inserted++;
    }

    fprintf(stdout, "Contents of hashmap:\n");
    print_hashmap(&map);

    // Randomly shuffle the order of retrieval
    if (verbose) {
        fprintf(stdout, "Retrieval order:\n");
        shuffle(indices, num_items, true);
    } else {
        shuffle(indices, num_items, false);
    }
    for (size_t i = 0; i < num_items; ++i) {
        node_data query = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        node_data found = hashmap_get(&map, query, polynomial_rolling_hash, node_data_matches);
        if (found.str && found.str_len) {
            num_retrieved++;
            if (verbose) {
                fprintf(stdout, "found.str = ");
                print_char_array(found.str, found.str_len, true);
                fprintf(stdout, "found.str_len = %zu\n", found.str_len);
            }
        }
    }

    // Randomly shuffle the order of deletion
    if (verbose) {
        fprintf(stdout, "Removal order:\n");
        shuffle(indices, num_items, true);
    } else {
        shuffle(indices, num_items, false);
    }

    for (size_t i = 0; i < num_items; ++i) {
        node_data data = {
            .str = argv[indices[i]],
            .str_len = strlen(argv[indices[i]]) + 1, // +1 for null character
        };
        hashmap_remove(&map, data, polynomial_rolling_hash, node_data_matches);
    }

    destroy_hashmap(&map);

    free(indices);

    fprintf(stdout, "# of inserted  items: %zu\n", num_inserted);
    fprintf(stdout, "# of retrieved items: %zu\n", num_retrieved);
    fprintf(stdout, "test_hashmap4 done\n");
}
