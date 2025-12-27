#ifndef INCLUDE_NODE
#define INCLUDE_NODE 1

#include <stddef.h>

/* Represents the data stored by a hashmap node */
typedef struct node_data node_data;
struct node_data {
    char* str;
    size_t str_len;
};

/* Allocate memory for a node_data struct and return a pointer to it. */
node_data* init_node_data(node_data);
/* Given a pointer to a node_data struct, free the memory stored there. */
void destroy_node_data(node_data*);
/* Return true if node_data structs have matching contents, false otherwise. */
bool node_data_matches(node_data, node_data);

#endif
