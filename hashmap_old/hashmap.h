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

// Helper functions used by insert and deletion methods of hashmap
hashmap_node* init_hashmap_node(node_data);
void destroy_hashmap_node(hashmap_node*);

hashmap init_hashmap(size_t);
void destroy_hashmap(hashmap*);

void hashmap_insert(hashmap*, node_data, size_t(*hash)(node_data, size_t));
node_data hashmap_get(hashmap*, node_data, size_t(*hash)(node_data, size_t), bool(*compare)(node_data, node_data));
void hashmap_remove(hashmap*, node_data, size_t(*hash)(node_data, size_t), bool(*compare)(node_data, node_data));

#endif
