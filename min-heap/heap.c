#include "heap.h"
#include <stdlib.h>
#include <string.h>

heap_node init_heap_node(size_t key, char* msg, size_t msg_len) {
    heap_node new = { };
    if (key && msg && msg_len) {
        new.msg = malloc(msg_len * sizeof(char));
        // Allocation failed
        if (!new.msg) return new;
        // Allocation succeeded
        memset(new.msg, 0, msg_len * sizeof(char));
        for (size_t i = 0; i < msg_len; ++i) {
            char c = msg[i];
            if (!c) break;
            new.msg[i] = c;
        }
        new.key = key;
        new.msg_len = msg_len;
    }
    return new;
}

void destroy_heap_node(heap_node* node) {
    if (node) {
        free(node->msg);
        node->msg = nullptr;
        node->msg_len = 0;
        node->key = 0;
    }
}
