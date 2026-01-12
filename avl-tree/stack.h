#ifndef INCLUDE_STACK
#define INCLUDE_STACK 1

#include "tree.h"
/* Stack is used for AVL tree traversal,
** hence why avl_node pointers are stored. */
typedef struct stack_val stack_val;
struct stack_val {
    avl_node* avl_node;
};

/* A single node of a stack. */
typedef struct stack_node stack_node;
struct stack_node {
    stack_node* next;
    stack_val val;
};

/* Push val to top */
void stack_push(stack_node** top, stack_val val);
/* Pop val from top (if it exists) */
stack_val stack_pop(stack_node** top);
/* Peek at val from top (if it exists) */
stack_val stack_peek(stack_node** top);
/* Deallocate a stack */
void stack_destroy(stack_node* top);

#endif
