#include "heap.h"
#include <stdlib.h>
#include <string.h>

heap_node* init_heap_node(size_t key, char* msg, size_t msg_len) {
    /* Initialize and allocate a new heap node and return a pointer to it.
    ** If allocation fails (or invalid parameters are given), return a nullptr.
    **
    ** :param key: used to determine the node's position during heapify operations.
    ** :param msg: text data stored by the node.
    ** :param msg_len: length of the node's text data. */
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
    /* Given a non-null pointer to a heap_node, deallocate it and its data.
    **
    ** :param node: pointer to a heap_node struct. */
    if (node) {
        free(node->msg);
        free(node);
        node = nullptr;
    }
}

bool node_is_smaller(heap_node a, heap_node b) {
    /* Used by heapify operations after inserting 
    ** or deleting a node from either a min-heap or a max-heap.
    **
    ** :param a: a heap_node struct.
    ** :param b: another heap_node struct. */
    return a.key < b.key;
}

heap init_heap(size_t capacity) {
    /* Initialize a new heap structure and allocate data for it.
    ** If allocation fails (or capacity is zero), return a heap struct
    ** where all its members are set to zero.
    **
    ** :param capacity: the # of items the heap can hold. */
    heap heap = { };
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

void destroy_heap(heap* heap) {
    /* Given a non-null pointer to a heap,
    ** deallocate the data in the heap structure.
    **
    ** :param heap: a pointer to a heap struct. */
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

void heapify_up_at_index(heap* heap, size_t i, bool is_min_heap, bool(*smaller)(heap_node, heap_node)) {
    /* Used after inserting a node into a heap to preserve heap ordering.
    **
    ** :param heap: a pointer to a heap struct.
    ** :param i: the index of the node to be heapified.
    ** :param is_min_heap: whether or not the given heap is a min-heap.
    ** :param smaller: pointer to a function that, given two heap_node structs,
    ** checks whether the 1st heap_node's key is smaller than the 2nd's. */
    if (heap && smaller && (i < heap->size)) {
        size_t parent = i ? ((i / 2) - ((i % 2 == 0) ? 1 : 0)) : 0;
        while (
            (i > 0) &&
            (heap->array[i]) &&
            (heap->array[parent]) &&
            // !(smaller(*heap->array[parent], *heap->array[i]))) {
            (is_min_heap ?
                (!(smaller(*heap->array[parent], *heap->array[i]))) :
                ((smaller(*heap->array[parent], *heap->array[i]))))) {
            heap_node* temp = heap->array[i];
            heap->array[i] = heap->array[parent];
            heap->array[parent] = temp;
            i = i ? ((i / 2) - ((i % 2 == 0) ? 1 : 0)) : 0;
            parent = i ? ((i / 2) - ((i % 2 == 0) ? 1 : 0)) : 0;
        }
    }
}

void heapify_down_at_index(heap* heap, size_t i, bool is_min_heap, bool(*smaller)(heap_node, heap_node)) {
    /* Used after deleting a node from a heap to preserve heap ordering.
    ** :param heap: a pointer to a heap struct.
    ** :param i: the index of the node to be heapified.
    ** :param is_min_heap: whether or not the given heap is a min-heap.
    ** :param smaller: pointer to a function that, given two heap_node structs,
    ** checks whether the 1st heap_node's key is smaller than the 2nd's. */
    if (heap && heap->size && (i < heap->size) && smaller) {
        while (true) {
            size_t swap_index = i;
            size_t left = (2 * i) + 1;
            size_t right = (2 * i) + 2;
            if (
                (left < heap->size) &&
                (heap->array[left]) &&
                (heap->array[swap_index]) &&
                // (smaller(*heap->array[left], *heap->array[swap_index]))) {
                (is_min_heap ?
                    (smaller(*heap->array[left], *heap->array[swap_index])) :
                    (!smaller(*heap->array[left], *heap->array[swap_index])))) {
                swap_index = left;
            }
            if (
                (right < heap->size) &&
                (heap->array[right]) &&
                (heap->array[swap_index]) &&
                // (smaller(*heap->array[right], *heap->array[swap_index]))) {
                (is_min_heap ?
                    (smaller(*heap->array[right], *heap->array[swap_index])) :
                    (!smaller(*heap->array[right], *heap->array[swap_index])))) {
                swap_index = right;
            }
            if (swap_index == i) {
                break;
            } else {
                heap_node* temp = heap->array[i];
                heap->array[i] = heap->array[swap_index];
                heap->array[swap_index] = temp;
                i = swap_index;
            }
        }
    }
}

void heap_insert(heap* heap, heap_node node, bool is_min_heap) {
    /* Add a new node to a heap by allocating data for it.
    ** If necessary, increase the size of the heap so it can hold the new node.
    ** If allocation fails, leave the heap alone.
    **
    ** :param heap: a pointer to a heap struct.
    ** :param node: a heap_node struct to be inserted into the given heap.
    ** :param is_min_heap: whether or not the given heap is a min-heap. */
    if (heap && node.key && node.msg && node.msg_len) {
        heap_node* new = init_heap_node(node.key, node.msg, node.msg_len);
        // Allocation failed
        if (!new) return;
        // Allocation succeeded
        if ((heap->size + 1) > (heap->capacity)) {
            size_t old_capacity = heap->capacity;
            size_t new_capacity = old_capacity * 2;
            size_t num_new_nodes = new_capacity - old_capacity;
            heap_node** new_array = realloc(heap->array, new_capacity * sizeof(heap_node*));
            // Re-allocation failed
            if (!new_array) {
                destroy_heap_node(new);
                return;
            }
            // Re-allocation succeeded
            heap->capacity = new_capacity;
            // It is possible for realloc() to move the memory to a new address
            if (new_array != heap->array) {
                heap->array = new_array;
            }
            heap_node** start_of_new_data = (heap->array) + num_new_nodes;
            memset(start_of_new_data, 0, num_new_nodes * sizeof(heap_node*));
        }
        heap->array[heap->size] = new;
        heap->size++;
        heapify_up_at_index(heap, heap->size-1, is_min_heap, node_is_smaller);
    }
}

heap_node heap_peek(heap* heap) {
    /* Get the topmost node of a heap (if possible).
    **
    ** :param heap: a pointer to a heap struct. */
    heap_node result = { };
    if (heap && heap->array[0]) {
        result.key = heap->array[0]->key;
        result.msg = heap->array[0]->msg;
        result.msg_len = heap->array[0]->msg_len;
    }
    return result;
}

void heap_remove(heap* heap, bool is_min_heap) {
    /* Remove a new node from a heap (if possible).
    **
    ** :param heap: a pointer to a heap struct.
    ** :param is_min_heap: whether or not the given heap is a min-heap. */
    if (heap && heap->size) {
        // Replace the root node with the node at the end of the array
        destroy_heap_node(heap->array[0]);
        heap->array[0] = heap->array[heap->size - 1];
        heap->array[heap->size - 1] = nullptr;
        heap->size--;
        // TODO: Heapify down
        heapify_down_at_index(heap, 0, is_min_heap, node_is_smaller);
    }
}
