#include "stack.h"
#include <stdlib.h>

stack_node* stack_node_init(binary_node* node) {
    /* Allocate storage for a new stack_node
    ** and return a pointer to it. */
    stack_node* new = malloc(sizeof(stack_node));
    // Allocation failed
    if (!new) return new;
    // Allocation succeeded
    new->next = nullptr;
    new->prev = nullptr;
    new->node = node;
    return new;
}

void stack_push(stack_node** top, binary_node* node) {
    /* Allocate a new node for the given key
    ** and push it on the stack. */
    if (top) {
        stack_node* new = stack_node_init(node);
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

binary_node* stack_pop(stack_node** top) {
    /* Retrieve the topmost item then 
    ** remove said item from the stack. */
    binary_node* ret = nullptr;
    if (top && *top) {
        // Stack is not empty
        ret = (*top)->node;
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

binary_node* stack_peek(stack_node** top) {
    /* Retrieve the topmost item without 
    ** removing said item from the stack. */
    binary_node* ret = nullptr;
    if (top && *top) {
        // Stack is not empty
        ret = (*top)->node;
    }
    return ret;
}

void stack_destroy(stack_node* top) {
    /* Destroy a stack given the address of its top. */
    while (top) {
        stack_pop(&top);
    }
}
