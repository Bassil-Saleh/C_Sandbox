#ifndef INCLUDE_TREE
#define INCLUDE_TREE 1

#include <stddef.h>

/* NOTE: if you make this signed or unsigned,
** make sure the key comparison logic is adjusted accordingly. */
typedef size_t avl_node_key;

typedef struct node_data node_data;
struct node_data {
    avl_node_key key;
    char* name;
    size_t name_len;
};

typedef struct avl_node avl_node;
struct avl_node {
    avl_node* parent;
    avl_node* left;
    avl_node* right;
    node_data* data;
    int balance_factor;
};

node_data* init_node_data(avl_node_key, char*, size_t);
void destroy_node_data(node_data*);

avl_node* init_avl_node(node_data);
void destroy_avl_node(avl_node*);
void destroy_avl_tree(avl_node*, bool);

avl_node* avl_tree_rotate(avl_node**, avl_node*, avl_node*, avl_node*);
void avl_tree_insert(avl_node**, node_data);
node_data avl_tree_get(avl_node*, avl_node_key, bool);
void avl_tree_delete_node(avl_node**, avl_node_key, bool);

#endif
