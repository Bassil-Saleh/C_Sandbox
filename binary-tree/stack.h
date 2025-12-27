#ifndef INCLUDE_STACK
#define INCLUDE_STACK 1

#include <stdint.h>
#include "tree.h"

typedef struct stack_node stack_node;
struct stack_node {
    stack_node* next;
    stack_node* prev;
    binary_node_key key;
};

stack_node* stack_node_init(binary_node_key key);
void stack_push(stack_node** top, binary_node_key key);
binary_node_key stack_pop(stack_node** top);
void stack_destroy(stack_node* top);

#endif
