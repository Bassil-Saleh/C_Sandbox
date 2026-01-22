#ifndef INCLUDE_HASHMAP
#define INCLUDE_HASHMAP 1

#include <stddef.h>
#include "node.h"

/* Represents a single node of a hashmap */
typedef struct hashmap_node hashmap_node;
struct hashmap_node {
    hashmap_node* next;
    node_data* data;
};

/* Represents a hashmap itself */
typedef struct hashmap hashmap;
struct hashmap {
    hashmap_node** array;
    size_t array_len;
};

// Helper functions used by insert and deletion methods:
/* Allocate memory for a single hashmap node */
hashmap_node* init_hashmap_node(node_data);
/* Deallocate memory for a single hashmap node */
void destroy_hashmap_node(hashmap_node*);

/* Allocate memory for a hashmap struct */
hashmap init_hashmap(size_t);
/* Deallocate memory for a hashmap struct */
void destroy_hashmap(hashmap*);

/* Given a node_data struct, create a hashmap node for it 
** and insert it into the given hashmap */
void hashmap_insert(hashmap*, node_data, size_t(*hash)(node_data, size_t), bool(*compare)(node_data, node_data));
/* Given a node_data struct, search for a hashmap node in 
** the given hashmap with matching data contents and 
** return those contents if they exist */
node_data hashmap_get(hashmap*, node_data, size_t(*hash)(node_data, size_t), bool(*compare)(node_data, node_data));
/* Given a node_data struct, search for a hashmap node in 
** the given hashmap with matching data contents 
** and delete that node */
void hashmap_remove(hashmap*, node_data, size_t(*hash)(node_data, size_t), bool(*compare)(node_data, node_data));

/* Print out the data stored at each index of the hashmap */
void print_hashmap(hashmap*);

#endif
