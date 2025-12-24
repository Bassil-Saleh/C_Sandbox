#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

void test1() {
    /* Push some values then destroy the stack. */
    printf("in test1...\n");
    int A[] = { 3, 1, 4, 1, 5, };
    size_t len = (sizeof(A))/(sizeof(A[0]));
    stack_node* my_stack = stack_init();
    for (size_t i = 0; i < len; ++i) {
        node_val val = { .id = A[i] };
        stack_push(&my_stack, val);
    }
    stack_destroy(my_stack);
    printf("test1 done\n");
}

void test2() {
    /* Try to pop off of an empty stack. */
    printf("in test2...\n");
    stack_node* my_stack = stack_init();
    node_val val = stack_pop(&my_stack);
    printf("val.id = %d\n", val.id);
    printf("test2 done\n");
}

void test3() {
    /* Push some values and then try popping off
    ** more than what was pushed on the stack. */
    printf("in test3...\n");
    int A[] = { 3, 1, 4, 1, 5, };
    size_t len = (sizeof(A))/(sizeof(A[0]));
    stack_node* my_stack = stack_init();
    for (size_t i = 0; i < len; ++i) {
        node_val val = { .id = A[i] };
        stack_push(&my_stack, val);
    }
    for (size_t i = 0; i < len+2; ++i) {
        node_val val = stack_pop(&my_stack);
        printf("val.id = %d\n", val.id);
    }
    printf("test3 done\n");
}

void test4() {
    printf("in test4...\n");
    /* Push some values, then pop some values, 
    ** then push some more, then pop more values 
    ** than there are on the stack. */
    int A[] = { 3, 1, 4, 1, 5, };
    int B[] = { 6, 7, 9, };
    size_t len_A = (sizeof(A))/(sizeof(A[0]));
    size_t len_B = (sizeof(B))/(sizeof(B[0]));
    stack_node* my_stack = stack_init();
    for (size_t i = 0; i < len_A; ++i) {
        node_val val = { .id = A[i] };
        stack_push(&my_stack, val);
    }
    for (size_t i = 0; i < len_A-3; ++i) {
        node_val val = stack_pop(&my_stack);
        printf("val.id = %d\n", val.id);
    }
    for (size_t i = 0; i < len_B; ++i) {
        node_val val = { .id = B[i] };
        stack_push(&my_stack, val);
    }
    for (size_t i = 0; i < len_A+3; ++i) {
        node_val val = stack_pop(&my_stack);
        printf("val.id = %d\n", val.id);
    }
    printf("test4 done\n");
}

void test5() {
    /* Try to destroy an empty stack. */
    printf("in test5...\n");
    stack_node* my_stack = stack_init();
    stack_destroy(my_stack);
    printf("test5 done\n");
}

int main(void) {
    test1();
    test2();
    test3();
    test4();
    test5();
    return EXIT_SUCCESS;
}
