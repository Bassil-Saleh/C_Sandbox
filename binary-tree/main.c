#include <stdio.h>
#include <stdlib.h>

#include "tree.h"
#include "stack.h"

int main(int argc, char* argv[argc+1]) {
    binary_node* tree = init_binary_node(1);
    tree->left = init_binary_node(2);
    tree->right = init_binary_node(3);
    tree->left->left = init_binary_node(4);
    tree->left->right = init_binary_node(5);
    tree->right->left = init_binary_node(6);
    tree->right->right = init_binary_node(7);

    // preorder_traversal(tree);
    // inorder_traversal(tree);
    postorder_traversal(tree);

    free(tree->right->right);
    free(tree->right->left);
    free(tree->left->right);
    free(tree->left->left);
    free(tree->right);
    free(tree->left);
    free(tree);

    return EXIT_SUCCESS;
}
