#ifndef INCLUDE_NODE
#define INCLUDE_NODE 1

#include <stddef.h>

typedef struct node_data node_data;
struct node_data {
    char* str;
    size_t str_len;
};

// node_data* init_node_data(char*, size_t);
node_data* init_node_data(node_data);
void destroy_node_data(node_data*);

bool node_data_matches(node_data, node_data);

#endif
