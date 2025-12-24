#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

void queue_test1() {
    /* Push some values on the queue. */
    printf("in queue_test1...\n");
    int A[] = { 3, 1, 4, 1, 5, };
    size_t len = (sizeof(A))/(sizeof(A[0]));
    queue my_queue = queue_init();
    node_val val = { .id = A[0] };
    queue_push(my_queue, val);
    val = queue_pop(my_queue);
    printf("val.id = %d\n", val.id);
    printf("queue_test1 done\n");
}

int main(void) {
    queue_test1();
    return EXIT_SUCCESS;
}
