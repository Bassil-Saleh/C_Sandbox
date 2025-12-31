#include "heap.h"
#include <stdlib.h>
#include <string.h>

heap_node* init_heap_node(size_t key, char* msg, size_t msg_len) {
    heap_node* new = nullptr;
    if (key && msg && msg_len) {
        new = malloc(sizeof(heap_node));
        // Allocation failed
        if (!new) return new;
        // Allocation succeeded
        new->msg = malloc(msg_len * sizeof(char));
        if (!(new->msg)) {
            // Allocation failed
            free(new);
            new = nullptr;
            return new;
        }
        // Allocation succeeded
        memset(new->msg, 0, msg_len * sizeof(char));
        for (size_t i = 0; i < msg_len; ++i) {
            char c = msg[i];
            if (!c) break;
            new->msg[i] = c;
        }
        new->key = key;
        new->msg_len = msg_len;
    }
    return new;
}

// heap_node init_heap_node(size_t key, char* msg, size_t msg_len) {
//     heap_node new = { };
//     if (key && msg && msg_len) {
//         new.msg = malloc(msg_len * sizeof(char));
//         // Allocation failed
//         if (!new.msg) return new;
//         // Allocation succeeded
//         memset(new.msg, 0, msg_len * sizeof(char));
//         for (size_t i = 0; i < msg_len; ++i) {
//             char c = msg[i];
//             if (!c) break;
//             new.msg[i] = c;
//         }
//         new.key = key;
//         new.msg_len = msg_len;
//     }
//     return new;
// }

void destroy_heap_node(heap_node* node) {
    if (node) {
        free(node->msg);
        free(node);
        node = nullptr;
    }
}

min_heap init_min_heap(size_t capacity) {
    min_heap heap = { };
    if (capacity) {
        heap.array = malloc(capacity * sizeof(heap_node*));
    }
    return heap;
}
