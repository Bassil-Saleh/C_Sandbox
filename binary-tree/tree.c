#include "tree.h"
#include <stdlib.h>

binary_node* init_binary_node(binary_node_key key) {
    binary_node* new = malloc(sizeof(binary_node));
    // Allocation failed
    if (!new) return new;
    // Allocation succeeded
    new->left = nullptr;
    new->right = nullptr;
    new->key = key;
    return new;
}
