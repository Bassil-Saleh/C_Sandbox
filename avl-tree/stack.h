#ifndef INCLUDE_STACK
#define INCLUDE_STACK 1

#include "tree.h"
typedef struct stack_val stack_val;
struct stack_val {
    avl_node* avl_node;
};

typedef struct stack_node stack_node;
struct stack_node {
    stack_node* next;
    stack_val val;
};

void stack_push(stack_node** top, stack_val val);
stack_val stack_pop(stack_node** top);
stack_val stack_peek(stack_node** top);
void stack_destroy(stack_node* top);

#endif
