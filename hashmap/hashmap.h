#ifndef INCLUDE_HASHMAP
#define INCLUDE_HASHMAP 1

#include <stddef.h>
#include "node.h"

typedef struct hashmap_node hashmap_node;
struct hashmap_node {
    hashmap_node* next;
    node_data* data;
};

typedef struct hashmap hashmap;
struct hashmap {
    hashmap_node** array;
    size_t array_len;
};

#endif
