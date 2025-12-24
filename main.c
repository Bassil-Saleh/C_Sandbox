#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

int main(void) {
    int A[] = { 3, 1, 4, 1, 5, };
    size_t len = (sizeof(A))/(sizeof(A[0]));
    stack_node* my_stack = stack_init();
    for (size_t i = 0; i < len; ++i) {
        node_val val = { .id = A[i] };
        stack_push(&my_stack, val);
    }
    // for (size_t i = 0; i < len; ++i) {
    //     node_val val = stack_pop(&my_stack);
    //     printf("val.id = %d\n", val.id);
    // }
    stack_destroy(my_stack);
    return EXIT_SUCCESS;
}
