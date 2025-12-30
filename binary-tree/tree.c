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

void inorder_traversal(binary_node* root) {
    if (root) {
        stack_node* stack = stack_node_init(root);
        // Allocation failed
        if (!stack) return;
        // Allocation succeeded

        // Each node is pushed twice.
        // The first occurence indicates the node and its right child has already been traversed.
        // The second occurence indicates to mark the node as visited and start traversing its right child.
        stack_push(&stack, root);
        binary_node* current = root->left;
        while (stack) {
            while (current) {
                stack_push(&stack, current);
                stack_push(&stack, current);
                current = current->left;
            }
            current = stack_peek(&stack);
            stack_pop(&stack);
            if (stack && current && (current == stack_peek(&stack))) {
                fprintf(stdout, "%ld, ", current->key);
                current = current->right;
            } else {
                current = nullptr;
            }
        }
        fprintf(stdout, "\n");

        stack_destroy(stack);
    }
}

void postorder_traversal(binary_node* root) {
    if (root) {
        stack_node* stack = stack_node_init(root);
        // Allocation failed
        if (!stack) return;
        // Allocation succeeded

        // Each node is pushed twice.
        // The first time is used to indicate that the node should be marked as visited since its right child was traversed.
        // The second time is used to indicate that the right child needs to be traversed.
        stack_push(&stack, root);
        binary_node* current = root->left;
        while (stack) {
            while (current) {
                stack_push(&stack, current);
                stack_push(&stack, current);
                current = current->left;
            }
            current = stack_peek(&stack);
            stack_pop(&stack);
            if (stack && current && (current == stack_peek(&stack))) {
                current = current->right;
            } else {
                fprintf(stdout, "%ld, ", current->key);
                current = nullptr;
            }
        }
        fprintf(stdout, "\n");

        stack_destroy(stack);
    }
}
