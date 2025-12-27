#ifndef INCLUDE_BINARY_TREE
#define INCLUDE_BINARY_TREE 1

#include <stdint.h>

typedef int64_t binary_node_key;

typedef struct binary_node binary_node;
struct binary_node {
    binary_node* left;
    binary_node* right;
    binary_node_key key;
};

binary_node* init_binary_node(binary_node_key);

void preorder_traversal(binary_node*);
void inorder_traversal(binary_node*);
void postorder_traversal(binary_node*);

#endif
