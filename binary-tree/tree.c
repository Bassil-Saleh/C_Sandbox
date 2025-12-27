#include "tree.h"
#include "stack.h"
#include <stdlib.h>
#include <stdio.h>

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

void preorder_traversal(binary_node* root) {
    if (root) {
        stack_node* stack = stack_node_init(root);
        // Allocation failed
        if (!stack) return;
        // Allocation succeeded
        while (stack) {
            binary_node* current = stack_pop(&stack);
            if (current) {
                fprintf(stdout, "%ld, ", current->key);
                if (current->right) {
                    stack_push(&stack, current->right);
                }
                if (current->left) {
                    stack_push(&stack, current->left);
                }
            }
        }
        fprintf(stdout, "\n");
        stack_destroy(stack);
    }
}
