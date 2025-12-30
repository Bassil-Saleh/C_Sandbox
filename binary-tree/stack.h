#ifndef INCLUDE_STACK
#define INCLUDE_STACK 1

#include <stdint.h>
#include "tree.h"

typedef struct stack_node stack_node;
struct stack_node {
    stack_node* next;
    stack_node* prev;
    binary_node* node;
};

stack_node* stack_node_init(binary_node*);
void stack_push(stack_node** top, binary_node*);
binary_node* stack_pop(stack_node** top);
binary_node* stack_peek(stack_node** top);
void stack_destroy(stack_node* top);

#endif
