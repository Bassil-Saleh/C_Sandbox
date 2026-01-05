#ifndef INCLUDE_HEAP_DATA_STRUCTURE
#define INCLUDE_HEAP_DATA_STRUCTURE 1

#include <stddef.h>

/* A single node structure for either a min-heap or max-heap. */
typedef struct heap_node heap_node;
struct heap_node {
    size_t key;
    char* msg;
    size_t msg_len;
};

/* A structure used to implement either min-heaps or max-heaps. */
typedef struct heap heap;
struct heap {
    size_t size;     // # of housed elements
    size_t capacity; // max # of elements
    heap_node** array;
};

/* Helper functions used by heap functions: */
/* Initialize a new heap node. */
heap_node* init_heap_node(size_t, char*, size_t);
/* Deallocate a heap node and its data. */
void destroy_heap_node(heap_node*);
/* Used after insertion to preserve heap ordering. */
void heapify_up_at_index(heap*, size_t, bool, bool(*smaller)(heap_node, heap_node));
/* Compare node keys (used by heapify operations). */
bool node_is_smaller(heap_node, heap_node);
/* Used after deletion to preserve heap ordering. */
void heapify_down_at_index(heap*, size_t, bool, bool(*smaller)(heap_node, heap_node));

/* Initialize a new heap structure. */
heap init_heap(size_t);
/* Deallocate a heap structure and its data. */
void destroy_heap(heap*);

/* Add a new node to a heap. */
void heap_insert(heap*, heap_node, bool);
/* Remove a new node from a heap. */
void heap_remove(heap*, bool);
/* Get the topmost node of a heap. */
heap_node heap_peek(heap*);

#endif
