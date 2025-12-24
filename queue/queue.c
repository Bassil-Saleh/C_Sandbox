#include "queue.h"
#include <stdlib.h>

queue queue_init() {
    queue new = (queue){
        .left = nullptr,
        .right = nullptr,
    };
    return new;
}

void queue_destroy(queue q) {
    while (q.left) {
        queue_pop(&q);
    }
}

void queue_push(queue* q, node_val val) {
    if (q) {
        queue_node* new = malloc(sizeof(queue_node));
        // Allocation failed
        if (!new) return;
        // Allocation succeeded
        new->val = val;
        new->next = nullptr;
        if ((*q).left == (*q).right) {
            if (!(*q).right) {
                // Queue is empty
                (*q).right = new;
                (*q).left = (*q).right;
            } else {
                // Queue has just one item
                (*q).right->next = new;
                (*q).right = new;
            }
        } else {
            (*q).right->next = new;
            (*q).right = new;
        }
    }
}

node_val queue_pop(queue* q) {
    node_val ret = { };
    if (q) {
        if ((*q).left) {
            ret = (*q).left->val;
            queue_node* temp = (*q).left;
            (*q).left = (*q).left->next;
            free(temp);
            temp = nullptr;
            if (!(*q).left) {
                // Queue is now empty
                (*q).right = (*q).left;
            }
        }
    }
    return ret;
}
