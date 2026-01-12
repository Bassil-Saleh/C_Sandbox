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
            });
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
            });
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
            });
    }
    for (size_t i = 0; i < num_args; ++i) {
        node_data result = avl_tree_get(tree, keys[i], true);
        // fprintf(stdout, "result.key = %zu, ", result.key);
        // if (result.name) {
        //     fprintf(stdout, "result.name = ");
        //     print_char_array(result.name, result.name_len, false);
        // }
        // fprintf(stdout, ", result.name_len = %zu\n", result.name_len);
    }
    fprintf(stdout, "------------------------------------------------------------\n");
    for (size_t i = 0; i < num_args; ++i) {
        avl_tree_delete_node(&tree, keys[i], true);
    }

    destroy_avl_tree(tree, true);
    free(keys);
}

void test_avl_tree_4() {
    size_t keys[] = {
        // 5438,
        // 7647,
        // 6742,
        // 7908,
        // 1468,
        // 7097,
        // 2946,
        // 6464,
        // 6446,
        // 2090,
        // 5160,

        6857,
        5731,
        4359,
        2011,
        3865,
        4392,
        2877,
        2663,
    };
    size_t num_keys = sizeof(keys) / sizeof(keys[0]);
    char name[] = {'a', '\0'};
    size_t name_len = sizeof(name) / sizeof(name[0]);
    avl_node* tree = init_avl_node(
        (node_data) {
            .key = keys[0],
            .name = name,
            .name_len = name_len,
        }
    );
    for (size_t i = 1; i < num_keys; ++i) {
        name[0]++;
        avl_tree_insert(
            &tree,
            (node_data) {
                .key = keys[i],
                .name = name,
                .name_len = name_len,
            }
        );
    }
    for (size_t i = 0; i < num_keys; ++i) {
        node_data result = avl_tree_get(tree, keys[i], true);
        fprintf(stdout, "result.key = %zu, ", result.key);
        if (result.name) {
            fprintf(stdout, "result.name = ");
            print_char_array(result.name, result.name_len, false);
        }
        fprintf(stdout, ", result.name_len = %zu\n", result.name_len);
    }
    for (size_t i = 0; i < num_keys; ++i) {
        avl_tree_delete_node(&tree, keys[i], true);
    }

    destroy_avl_tree(tree, true);
}
