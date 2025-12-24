#include "queue.h"
#include "queue_tests.h"
#include <stdio.h>
#include <stddef.h>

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

void queue_test2() {
    /* Try to destroy an empty queue. */
    printf("in queue_test2...\n");

    queue my_queue = queue_init();
    queue_destroy(my_queue);

    printf("queue_test2 done\n");
}

void queue_test3() {
    /* Push some values to the queue,
    ** then destroy the queue. */
    printf("in queue_test3...\n");

    int A[] = { 3, 1, 4, 1, 5, };
    size_t len = (sizeof(A))/(sizeof(A[0]));
    queue my_queue = queue_init();

    for (size_t i = 0; i < len; ++i) {
        node_val val = { .id = A[i] };
        queue_push(&my_queue, val);
    }

    queue_destroy(my_queue);

    printf("queue_test3 done\n");
}

void queue_test4() {
    /* Push some values, pop some values,
    ** push more values, pop more values 
    ** than what was pushed. */
    printf("in queue_test4...\n");

    int A[] = { 3, 1, 4, 1, 5, };
    int B[] = { 1, 8, 7, 7, };
    size_t len_A = (sizeof(A))/(sizeof(A[0]));
    size_t len_B = (sizeof(B))/(sizeof(B[0]));
    queue my_queue = queue_init();

    for (size_t i = 0; i < len_A; ++i) {
        node_val val = { .id = A[i] };
        queue_push(&my_queue, val);
    }
    for (size_t i = 0; i < len_A-3; ++i) {
        node_val val = queue_pop(&my_queue);
        printf("val.id = %d\n", val.id);
    }
    for (size_t i = 0; i < len_B; ++i) {
        node_val val = { .id = B[i] };
        queue_push(&my_queue, val);
    }
    for (size_t i = 0; i < len_A+len_B; ++i) {
        node_val val = queue_pop(&my_queue);
        printf("val.id = %d\n", val.id);
    }

    printf("queue_test4 done\n");
}

void queue_test5() {
    /* Try to pop from an empty queue. */
    printf("in queue_test5...\n");

    queue my_queue = queue_init();
    node_val val = queue_pop(&my_queue);
    printf("val.id = %d\n", val.id);
    val = queue_pop(&my_queue);
    printf("val.id = %d\n", val.id);

    printf("queue_test5 done\n");
}
