#ifndef INCLUDE_HEAP_DATA_STRUCTURE
#define INCLUDE_HEAP_DATA_STRUCTURE 1

#include <stddef.h>

typedef struct heap_node heap_node;
struct heap_node {
    size_t key;
    char* msg;
    size_t msg_len;
};

typedef struct heap heap;
struct heap {
    size_t size;     // # of housed elements
    size_t capacity; // max # of elements
    heap_node** array;
};

/* Helper functions to be used by min_heap functions */
heap_node* init_heap_node(size_t, char*, size_t);
void destroy_heap_node(heap_node*);
void heapify_up_at_index(heap*, size_t, bool, bool(*smaller)(heap_node, heap_node));
bool node_is_smaller(heap_node, heap_node);
void heapify_down_at_index(heap*, size_t, bool, bool(*smaller)(heap_node, heap_node));

heap init_min_heap(size_t);
void destroy_min_heap(heap*);

void min_heap_insert(heap*, heap_node);
void min_heap_remove(heap*);
heap_node min_heap_peek(heap*);

#endif
