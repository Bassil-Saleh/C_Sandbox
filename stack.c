#include "stack.h"
#include <stdlib.h>

stack_node* stack_init() {
    return nullptr;
}

void stack_push(stack_node* top, node_val val) {
    stack_node* new = malloc(sizeof(stack_node));
    // Allocation failed
    if (!new) return;
    // Allocation succeeded
    new->val = val;
    if (top) {
        // Stack is not empty
        top->next = new;
        new->prev = top;
    }
    top = new;
    // if (!top) {
    //     // Stack is empty
    //     top = new;
    // } else {
    //     // Stack is not empty
    //     top->next = new;
    //     new->prev = top;
    //     top = new;
    // }
}

node_val stack_pop(stack_node* top) {
    node_val ret = { };
    if (top) {
        // Stack is not empty
        ret = top->val;
        // Delete topmost element
        stack_node* temp = top;
        top = top->prev;
        free(temp);
        if (top) {
            // Stack is not empty after deleting one item
            top->next = nullptr;
        }
    }
    return ret;
}

void stack_destroy(stack_node* top) {
    while (top) {
        stack_pop(top);
    }
}
