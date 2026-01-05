#include "stack.h"
#include <stdlib.h>

stack_node* stack_init() {
    return nullptr;
}

void stack_push(stack_node** top, node_val val) {
    /* Push a value on the stack and update the 
    ** address of the top of the stack accordingly. */
    if (top) {
        stack_node* new = malloc(sizeof(stack_node));
        // Allocation failed
        if (!new) return;
        // Allocation succeeded
        new->val = val;
        new->next = nullptr;
        new->prev = nullptr;
        if (*top) {
            // Stack is not empty
            (*top)->next = new;
            new->prev = *top;
        }
        *top = new;
    }
}

node_val stack_pop(stack_node** top) {
    /* Pop a value off the stack and update the 
    ** address of the top of the stack accordingly,
    ** then return said value. */
    node_val ret = { };
    if (top) {
        if (*top) {
            // Stack is not empty
            ret = (*top)->val;
            // Delete topmost element
            stack_node* temp = *top;
            *top = (*top)->prev;
            free(temp);
            if (*top) {
                // Stack is not empty after deleting one item
                (*top)->next = nullptr;
            }
        }
    }
    return ret;
}

void stack_destroy(stack_node* top) {
    /* Destroy a stack given the address to its top. */
    while (top) {
        stack_pop(&top);
    }
}
