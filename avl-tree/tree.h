#ifndef INCLUDE_TREE
#define INCLUDE_TREE 1

#include <stddef.h>

/* NOTE: if you make this signed or unsigned,
** make sure the key comparison logic is adjusted accordingly. */
typedef size_t avl_node_key;

/* Represents data stored by an AVL node
** (name, key, etc.) */
typedef struct node_data node_data;
struct node_data {
    avl_node_key key;
    char* name;
    size_t name_len;
};

/* Represents a single node of an AVL tree. */
typedef struct avl_node avl_node;
struct avl_node {
    avl_node* parent;
    avl_node* left;
    avl_node* right;
    node_data* data;
    int balance_factor;
};

/* Helper functions to be used by init_avl_node, destroy_avl_node */
/* Initialize internal data for an AVL tree node */
node_data* init_node_data(avl_node_key, char*, size_t);
/* Destroy internal data for an AVL tree node */
void destroy_node_data(node_data*);

/* Helper functions to be used by avl_tree_insert, avl_tree_delete_node, destroy_avl_tree */
/* Initialize a single AVL tree node so it can be inserted into a tree */
avl_node* init_avl_node(node_data);
/* Destroy a single AVL tree node */
void destroy_avl_node(avl_node*);

/* Destroy an entire AVL tree */
void destroy_avl_tree(avl_node*, bool);

/* Helper function used by avl_tree_insert, avl_tree_delete_node.
   Rotate 3 nodes in an AVL tree and update the tree's root if necessary */
avl_node* avl_tree_rotate(avl_node**, avl_node*, avl_node*, avl_node*);
/* Insert a node into an AVL tree */
void avl_tree_insert(avl_node**, node_data);
/* Given a key, retrieve a node from an AVL tree with said key (if it exists) */
node_data avl_tree_get(avl_node*, avl_node_key, bool);
/* Given a key, delete a node from an AVL tree with said key (if it exists) */
void avl_tree_delete_node(avl_node**, avl_node_key, bool);

#endif
