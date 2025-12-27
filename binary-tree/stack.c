#include "stack.h"
#include <stdlib.h>

stack_node* stack_node_init(binary_node_key key) {
    /* Allocate storage for a new stack_node
    ** and return a pointer to it. */
    stack_node* new = malloc(sizeof(stack_node));
    // Allocation failed
    if (!new) return new;
    // Allocation succeeded
    new->next = nullptr;
    new->prev = nullptr;
    new->key = key;
    return new;
}

void stack_push(stack_node** top, binary_node_key key) {
    /* Allocate a new node for the given key
    ** and push it on the stack. */
    if (top) {
        stack_node* new = stack_node_init(key);
        // Allocation failed
        if (!new) return;
        // Allocation succeeded
        if (*top) {
            // Stack is not empty
            (*top)->next = new;
            new->prev = *top;
        }
        *top = new;
    }
}

binary_node_key stack_pop(stack_node** top) {
    /* Retrieve the key of the topmost item
    ** then remove said item from the stack. */
    binary_node_key ret = 0;
    if (top && *top) {
        // Stack is not empty
        ret = (*top)->key;
        // Delete topmost element
        stack_node* temp = *top;
        *top = (*top)->prev;
        free(temp);
        if (*top) {
            // Stack is not empty after deleting one item
            (*top)->next = nullptr;
        }
    }
    return ret;
}

void stack_destroy(stack_node* top) {
    /* Destroy a stack given the address of its top. */
    while (top) {
        stack_pop(&top);
    }
}
