#include "test.h"
#include "tree.h"
#include "util.h"
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void test_avl_tree_1(int argc, char* argv[argc+1]) {
    /* Test AVL tree insertion and tree destruction. */
    if (argc <= 1) return;

    time_t seed = time(nullptr);
    srand(seed);

    size_t num_args = argc - 1;

    avl_node* tree = init_avl_node(
        (node_data) {
            .key = (rand() % 10000) + 1,
            .name = argv[1],
            .name_len = strlen(argv[1]) + 1,
        }
    );

    for (size_t i = 2; i <= num_args; ++i) {
        avl_tree_insert(
            &tree,
            (node_data) {
                .key = (rand() % 10000) + 1,
                .name = argv[i],
                .name_len = strlen(argv[i]) + 1,
            }
        );
    }

    destroy_avl_tree(tree, true);
}

void test_avl_tree_2(int argc, char* argv[argc+1]) {
    /* Test AVL tree insertion, retrieval, and tree destruction. */
    if (argc <= 1) return;

    time_t seed = time(nullptr);
    srand(seed);

    size_t num_args = argc - 1;

    avl_node_key* keys = malloc(num_args * sizeof(avl_node_key));
    // Allocation failed
    if (!keys) return;
    // Allocation succeeded
    for (size_t i = 0; i < num_args; ++i) {
        keys[i] = (rand() % 10000) + 1;
    }

    avl_node* tree = init_avl_node(
        (node_data) {
            .key = keys[0],
            .name = argv[1],
            .name_len = strlen(argv[1]) + 1,
        }
    );

    for (size_t i = 2; i <= num_args; ++i) {
        avl_tree_insert(
            &tree,
            (node_data) {
                .key = keys[i-1],
                .name = argv[i],
                .name_len = strlen(argv[i]) + 1,
            }
        );
    }
    for (size_t i = 0; i < num_args; ++i) {
        node_data result = avl_tree_get(tree, keys[i], true);
        fprintf(stdout, "result.key = %zu, ", result.key);
        if (result.name) {
            fprintf(stdout, "result.name = ");
            print_char_array(result.name, result.name_len, false);
        }
        fprintf(stdout, ", result.name_len = %zu\n", result.name_len);
    }
    fprintf(stdout, "------------------------------------------------------------\n");

    destroy_avl_tree(tree, true);
    free(keys);
}

void test_avl_tree_3(int argc, char* argv[argc+1]) {
    /* Test AVL tree insertion, retrieval, deletion, and tree destruction. */
    if (argc <= 1) return;

    time_t seed = time(nullptr);
    srand(seed);

    size_t num_args = argc - 1;

    avl_node_key* keys = malloc(num_args * sizeof(avl_node_key));
    // Allocation failed
    if (!keys) return;
    // Allocation succeeded
    for (size_t i = 0; i < num_args; ++i) {
        keys[i] = (rand() % 10000) + 1;
    }

    avl_node* tree = init_avl_node(
        (node_data) {
            .key = keys[0],
            .name = argv[1],
            .name_len = strlen(argv[1]) + 1,
        }
    );

    for (size_t i = 2; i <= num_args; ++i) {
        avl_tree_insert(
            &tree,
            (node_data) {
                .key = keys[i-1],
                .name = argv[i],
                .name_len = strlen(argv[i]) + 1,
            }
        );
    }
    for (size_t i = 0; i < num_args; ++i) {
        node_data result = avl_tree_get(tree, keys[i], true);
        fprintf(stdout, "result.key = %zu, ", result.key);
        if (result.name) {
            fprintf(stdout, "result.name = ");
            print_char_array(result.name, result.name_len, false);
        }
        fprintf(stdout, ", result.name_len = %zu\n", result.name_len);
    }
    fprintf(stdout, "------------------------------------------------------------\n");
    for (size_t i = 0; i < num_args; ++i) {
        avl_tree_delete_node(&tree, keys[i], true);
    }

    destroy_avl_tree(tree, true);
    free(keys);
}

void test_avl_tree_4() {
    /* Insert some random keys,
    ** delete some of the keys,
    ** add more random keys,
    ** then delete them,
    ** then destroy the tree. */
    time_t seed = time(nullptr);
    srand(seed);

    size_t num_keys = 10000;
    avl_node_key* keys = malloc(num_keys * sizeof(avl_node_key));
    // Allocation failed
    if (!keys) return;
    // Allocation succeeded
    for (size_t i = 0; i < num_keys; ++i) {
        keys[i] = (rand() % 10000000) + 1;
    }

    // Insert the first 4000
    avl_node* tree = init_avl_node(
        (node_data) {
            .key = keys[0],
            .name = "test",
            .name_len = strlen("test") + 1,
        }
    );
    for (size_t i = 1; i < 4000; ++i) {
        avl_tree_insert(
            &tree,
            (node_data) {
                .key = keys[i],
                .name = "test",
                .name_len = strlen("test") + 1,
            }
        );
    }
    // Retrieve the first 4000
    for (size_t i = 0; i < 4000; ++i) {
        avl_tree_get(tree, keys[i], true);
    }
    fprintf(stdout, "------------------------------------------------------------\n");
    // Delete the first 3000
    for (size_t i = 0; i < 3000; ++i) {
        avl_tree_delete_node(&tree, keys[i], true);
    }
    fprintf(stdout, "------------------------------------------------------------\n");
    // Retrieve the remaining 1000
    for (size_t i = 3000; i < 4000; ++i) {
        avl_tree_get(tree, keys[i], true);
    }
    fprintf(stdout, "------------------------------------------------------------\n");
    // Insert the last 6000
    for (size_t i = 4000; i < num_keys; ++i) {
        avl_tree_insert(
            &tree,
            (node_data) {
                .key = keys[i],
                .name = "test",
                .name_len = strlen("test") + 1,
            }
        );
    }
    // Retrieve the last 6000
    for (size_t i = 4000; i < num_keys; ++i) {
        avl_tree_get(tree, keys[i], true);
    }
    fprintf(stdout, "------------------------------------------------------------\n");
    // Delete the first 4000 out of the last 6000
    for (size_t i = 4000; i < 8000; ++i) {
        avl_tree_delete_node(&tree, keys[i], true);
    }
    fprintf(stdout, "------------------------------------------------------------\n");
    // Retrieve the last 2000 out of the last 6000
    for (size_t i = 8000; i < num_keys; ++i) {
        avl_tree_get(tree, keys[i], true);
    }

    destroy_avl_tree(tree, true);
    free(keys);
}

void test_avl_tree_5() {
    /* Test out retrieval after inserting a lot of keys. */
    time_t seed = time(nullptr);
    srand(seed);

    size_t num_keys = 100000;
    avl_node_key* keys = malloc(num_keys * sizeof(avl_node_key));
    // Allocation failed
    if (!keys) return;
    // Allocation succeeded
    for (size_t i = 0; i < num_keys; ++i) {
        keys[i] = (rand() % 100000000) + 1;
    }

    // Insert all the keys
    avl_node* tree = init_avl_node(
        (node_data) {
            .key = keys[0],
            .name = "test",
            .name_len = strlen("test") + 1,
        }
    );
    for (size_t i = 1; i < num_keys; ++i) {
        avl_tree_insert(
            &tree,
            (node_data) {
                .key = keys[i],
                .name = "test",
                .name_len = strlen("test") + 1,
            }
        );
    }
    // Retrieve all the keys
    for (size_t i = 0; i < num_keys; ++i) {
        avl_tree_get(tree, keys[i], true);
    }
    fprintf(stdout, "------------------------------------------------------------\n");

    destroy_avl_tree(tree, true);
    free(keys);
}

void test_avl_tree_6() {
    /* Test out deletion after inserting a lot of keys. */
    time_t seed = time(nullptr);
    srand(seed);

    size_t num_keys = 100000;
    avl_node_key* keys = malloc(num_keys * sizeof(avl_node_key));
    // Allocation failed
    if (!keys) return;
    // Allocation succeeded
    for (size_t i = 0; i < num_keys; ++i) {
        keys[i] = (rand() % 100000000) + 1;
    }

    // Insert all the keys
    avl_node* tree = init_avl_node(
        (node_data) {
            .key = keys[0],
            .name = "test",
            .name_len = strlen("test") + 1,
        }
    );
    for (size_t i = 1; i < num_keys; ++i) {
        avl_tree_insert(
            &tree,
            (node_data) {
                .key = keys[i],
                .name = "test",
                .name_len = strlen("test") + 1,
            }
        );
    }
    // Delete all the keys
    for (size_t i = 0; i < num_keys; ++i) {
        avl_tree_delete_node(&tree, keys[i], true);
    }
    fprintf(stdout, "------------------------------------------------------------\n");

    destroy_avl_tree(tree, true);
    free(keys);
}
