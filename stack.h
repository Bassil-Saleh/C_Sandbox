#ifndef INCLUDE_STACK
#define INCLUDE_STACK
typedef int stack_val;

typedef struct stack_node stack_node;
struct stack_node {
    stack_node* next;
    stack_node* prev;
    stack_val val;
};

stack_node* stack_init();
void stack_push(stack_node* stack, stack_val val);
stack_val stack_pop();
void stack_destroy(stack_node* top);

#endif