#include "test.h"
#include "tree.h"
#include <time.h>
#include <stdlib.h>
#include <string.h>

void test_avl_tree_1(int argc, char* argv[argc+1]) {
    /* Test AVL tree insertion and deletion. */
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
