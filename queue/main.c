#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

void queue_test1() {
    /* Push some values on the queue,
    ** then pop more than what was pushed. */
    printf("in queue_test1...\n");
    int A[] = { 3, 1, 4, 1, 5, };
    size_t len = (sizeof(A))/(sizeof(A[0]));
    queue my_queue = queue_init();
    for (size_t i = 0; i < len; ++i) {
        node_val val = { .id = A[i] };
        queue_push(&my_queue, val);
    }
    for (size_t i = 0; i < len+2; ++i) {
        node_val val = queue_pop(&my_queue);
        printf("val.id = %d\n", val.id);
    }
    printf("queue_test1 done\n");
}

int main(void) {
    queue_test1();
    return EXIT_SUCCESS;
}
