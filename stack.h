#ifndef INCLUDE_STACK
#define INCLUDE_STACK 1
typedef struct node_val node_val;
struct node_val {
    int id;
};

typedef struct stack_node stack_node;
struct stack_node {
    stack_node* next;
    stack_node* prev;
    node_val val;
};

stack_node* stack_init();
void stack_push(stack_node** top, node_val val);
node_val stack_pop(stack_node** top);
void stack_destroy(stack_node* top);

#endif
