#include "stack.h"
#include <stdlib.h>

void stack_push(stack_node** top, stack_val val) {
    /* Push a value on the stack and update the 
    ** address of the top of the stack accordingly. */
    if (top && *top && val.avl_node) {
        stack_node* new = malloc(sizeof(stack_node));
        // Allocation failed
        if (!new) return;
        // Allocation succeeded
        new->val = val;
        new->next = nullptr;
        if (*top) {
            // Stack is not empty
            new->next = *top;
        }
        *top = new;
    }
}

stack_val stack_pop(stack_node** top) {
    stack_val ret = { };
    if (top && *top) {
        // Stack is not empty
        ret = (*top)->val;
        // Delete topmost element
        stack_node* temp = *top;
        *top = (*top)->next;
        free(temp);
    }
    return ret;
}

void stack_destroy(stack_node* top) {
    /* Destroy a stack given the address to its top. */
    while (top) {
        stack_pop(&top);
    }
}
