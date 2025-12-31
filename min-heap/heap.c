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
        // Allocation failed
        if (!heap.array) return heap;
        // Allocation succeeded
        memset(heap.array, 0, capacity * sizeof(heap_node*));
        heap.capacity = capacity;
        heap.size = 0;
    }
    return heap;
}

void destroy_min_heap(min_heap* heap) {
    if (heap) {
        for (size_t i = 0; i < heap->capacity; ++i) {
            if (heap->array[i]) {
                destroy_heap_node(heap->array[i]);
                heap->array[i] = nullptr;
            }
        }
        free(heap->array);
        heap->array = nullptr;
        heap->capacity = 0;
        heap->size = 0;
    }
}
