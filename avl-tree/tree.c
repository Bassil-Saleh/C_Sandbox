#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "tree.h"
#include "stack.h"
#include "util.h"

node_data* init_node_data(avl_node_key key, char* name, size_t name_len) {
    node_data* new = nullptr;
    if (key && name && name_len) {
        new = malloc(sizeof(node_data));
        // Allocation failed
        if (!new) return new;
        // Allocation succeeded
        new->name = malloc(name_len * sizeof(char));
        if (!new->name) {
            // Allocation failed
            free(new);
            new = nullptr;
            return new;
        }
        // Allocation succeeded
        memset(new->name, 0, name_len);
        for (size_t i = 0; i < name_len; ++i) {
            char c = name[i];
            if (!c) break;
            new->name[i] = c;
        }
        new->key = key;
        new->name_len = name_len;
    }
    return new;
}

void destroy_node_data(node_data* data) {
    if (data) {
        free(data->name);
        free(data);
    }
}

avl_node* init_avl_node(node_data data) {
    avl_node* new = nullptr;
    if (data.key && data.name && data.name_len) {
        new = malloc(sizeof(avl_node));
        // Allocation failed
        if (!new) return new;
        // Allocation succeeded
        new->data = init_node_data(data.key, data.name, data.name_len);
        if (!new->data) {
            // Allocation failed
            free(new);
            new = nullptr;
            return new;
        }
        // Allocation succeeded
        new->balance_factor = 0;
        new->left = nullptr;
        new->parent = nullptr;
        new->right = nullptr;
    }
    return new;
}

void destroy_avl_node(avl_node* node) {
    if (node) {
        destroy_node_data(node->data);
        free(node);
    }
}

void avl_tree_rotate(avl_node** root, avl_node* A, avl_node* B, avl_node* C) {
    if (root && *root && A && B && C) {
        // Rotation cases
        if ((A->right == B) && (B->right == C)) {
            // Left rotation
            A->right = B->left;
            if (B->left) {
                B->left->parent = A;
            }
            B->left = A;
            B->parent = A->parent;
            if (A->parent) {
                if (A->parent->left == A) {
                    A->parent->left = B;
                } else {
                    A->parent->right = B;
                }
            }
            A->parent = B;
            if (!B->parent) {
                // B is now the root of the tree
                *root = B;
            }
        } else if ((A->left == B) && (B->left == C)) {
            // Right rotation
            A->left = B->right;
            if (B->right) {
                B->right->parent = A;
            }
            B->right = A;
            B->parent = A->parent;
            if (A->parent) {
                if (A->parent->left == A) {
                    A->parent->left = B;
                } else {
                    A->parent->right = B;
                }
            }
            A->parent = B;
            if (!B->parent) {
                // B is now the root of the tree
                *root = B;
            }
        } else if ((A->right == B) && (B->left == C)) {
            // Right-left rotation
            A->right = C->left;
            if (C->left) {
                C->left->parent = A;
            }
            C->left = A;
            B->left = C->right;
            if (C->right) {
                C->right->parent = B;
            }
            C->right = B;
            C->parent = A->parent;
            if (A->parent) {
                if (A->parent->left == A) {
                    A->parent->left = C;
                } else {
                    A->parent->right = C;
                }
            }
            A->parent = C;
            B->parent = C;
            if (!C->parent) {
                // C is now the root node
                *root = C;
            }
        } else if ((A->left == B) && (B->right == C)) {
            // Left-right rotation
            A->left = C->right;
            if (C->right) {
                C->right->parent = A;
            }
            C->right = A;
            B->right = C->left;
            if (C->left) {
                C->left->parent = B;
            }
            C->left = B;
            C->parent = A->parent;
            if (A->parent) {
                if (A->parent->left == A) {
                    A->parent->left = C;
                } else {
                    A->parent->right = C;
                }
            }
            A->parent = C;
            B->parent = C;
            if (!C->parent) {
                // C is now the root node
                *root = C;
            }
        }
        // Update the balance factors of nodes A, B, and C.
        if (A->left && !A->right) {
            A->balance_factor = 1;
        } else if (!A->left && A->right) {
            A->balance_factor = -1;
        } else {
            A->balance_factor = 0;
        }
        if (B->left && !B->right) {
            B->balance_factor = 1;
        } else if (!B->left && B->right) {
            B->balance_factor = -1;
        } else {
            B->balance_factor = 0;
        }
        if (C->left && !C->right) {
            C->balance_factor = 1;
        } else if (!C->left && C->right) {
            C->balance_factor = -1;
        } else {
            C->balance_factor = 0;
        }
    }
}

void avl_tree_insert(avl_node** root, node_data data) {
    if (root && *root && data.key && data.name && data.name_len) {
        avl_node* current = *root;
        while (current->left || current->right) {
            if (data.key < current->data->key) {
                if (current->left) {
                    current = current->left;
                } else {
                    break;
                }
            } else if (data.key > current->data->key) {
                if (current->right) {
                    current = current->right;
                } else {
                    break;
                }
            } else {
                // A node with the same key exists,
                // don't insert anything
                return;
            }
        }
        // Used to indicate where to start when traversing up to the root node
        avl_node* start = nullptr;
        if (data.key < current->data->key) {
            current->left = init_avl_node(data);
            // Allocation failed
            if (!current->left) return;
            // Allocation succeeded
            start = current->left;
            current->left->parent = current;
        } else if (data.key > current->data->key) {
            current->right = init_avl_node(data);
            // Allocation failed
            if (!current->right) return;
            // Allocation succeeded
            start = current->right;
            current->right->parent = current;
        } else {
            // A node with the same key exists,
            // don't insert anything
            return;
        }
        // Update the balance factors of the nodes from
        // the new node's parent all the way to the root node.
        // balance factor = (height of left subtree) - (height of right subtree)
        // If at any point you encounter a node whose balance factor is 2 or -2, perform a rotation.
        if (!start) return;
        current = start;
        while (current) {
            if (current->parent) {
                if (current->parent->left == current) {
                    // Current is the left child of parent
                    if (current->parent->balance_factor < 0) {
                        // Height increase of current is absorbed at its parent,
                        // so don't update the other nodes.
                        current->parent->balance_factor++;
                        return;
                    }
                    current->parent->balance_factor++;
                } else if (current->parent->right == current) {
                    // Current is the right child of parent
                    if (current->parent->balance_factor > 0) {
                        // Height increase of current is absorbed at its parent,
                        // so don't update the other nodes.
                        current->parent->balance_factor--;
                        return;
                    }
                    current->parent->balance_factor--;
                }
                if ((current->parent->balance_factor >= 2) || (current->parent->balance_factor <= -2)) {
                    // Find nodes A, B, and C then perform a rotation
                    avl_node* A = current->parent;
                    avl_node* B = nullptr;
                    avl_node* C = nullptr;
                    avl_node* temp = start;
                    while (temp) {
                        if ((temp == A->left) || (temp == A->right)) {
                            B = temp;
                            break;
                        }
                        temp = temp->parent;
                    }
                    if (!B) return;
                    temp = start;
                    while (temp) {
                        if ((temp == B->left) || (temp == B->right)) {
                            C = temp;
                            break;
                        }
                        temp = temp->parent;
                    }
                    if (!C) return;
                    avl_tree_rotate(root, A, B, C);
                    return;
                }
            }
            current = current->parent;
        }
    }
}

// void avl_tree_insert(avl_node** root, node_data data) {
//     // TODO: implement tree rebalancing after insertion
//     if (root && *root && data.key && data.name && data.name_len) {
//         avl_node* current = *root;
//         while (current->left || current->right) {
//             if (data.key < current->data->key) {
//                 if (current->left) {
//                     current = current->left;
//                 } else {
//                     break;
//                 }
//             } else if (data.key > current->data->key) {
//                 if (current->right) {
//                     current = current->right;
//                 } else {
//                     break;
//                 }
//             } else {
//                 // A node with the same key exists,
//                 // don't insert anything
//                 return;
//             }
//         }
//         // Used to indicate where to start when traversing up to the root node
//         avl_node* start = nullptr;
//         if (data.key < current->data->key) {
//             current->left = init_avl_node(data);
//             // Allocation failed
//             if (!current->left) return;
//             // Allocation succeeded
//             start = current->left;
//             current->left->parent = current;
//         } else if (data.key > current->data->key) {
//             current->right = init_avl_node(data);
//             // Allocation failed
//             if (!current->right) return;
//             // Allocation succeeded
//             start = current->right;
//             current->right->parent = current;
//         } else {
//             // A node with the same key exists,
//             // don't insert anything
//             return;
//         }
//         // Update the balance factors of all nodes from
//         // the new node's parent all the way to the root node.
//         // balance factor = (height of left subtree) - (height of right subtree)
//         if (!start) return;
//         while (true) {
//             current = start;
//             while (current) {
//                 if (current->parent) {
//                     if (current->parent->left == current) {
//                         // Current is the left child of parent
//                         if (current->parent->balance_factor < 0) {
//                             // Height increase of current is absorbed at its parent,
//                             // so don't update the other nodes.
//                             current->parent->balance_factor++;
//                             break;
//                         }
//                         current->parent->balance_factor++;
//                     } else if (current->parent->right == current) {
//                         // Current is the right child of parent
//                         if (current->parent->balance_factor > 0) {
//                             // Height increase of current is absorbed at its parent,
//                             // so don't update the other nodes.
//                             current->parent->balance_factor--;
//                             break;
//                         }
//                         current->parent->balance_factor--;
//                     }
//                 }
//                 current = current->parent;
//             }
//             // Find the 1st node on the path from the new node
//             // to the root with a balance factor of 2 or -2.
//             current = start;
//             avl_node* A = nullptr;
//             while (current) {
//                 if ((current->balance_factor >= 2) || (current->balance_factor <= -2)) {
//                     A = current;
//                     break;
//                 }
//                 current = current->parent;
//             }
//             if (!A) return;
//             avl_node* B = nullptr;
//             avl_node* C = nullptr;
//             current = start;
//             while (current) {
//                 if ((current == A->left) || (current == A->right)) {
//                     B = current;
//                     break;
//                 }
//                 current = current->parent;
//             }
//             if (!B) return;
//             current = start;
//             while (current) {
//                 if ((current == B->left) || (current == B->right)) {
//                     C = current;
//                     break;
//                 }
//                 current = current->parent;
//             }
//             if (!C) return;
//             // Rotation cases
//             if ((A->right == B) && (B->right == C)) {
//                 // Left rotation
//                 A->right = B->left;
//                 if (B->left) {
//                     B->left->parent = A;
//                 }
//                 B->left = A;
//                 B->parent = A->parent;
//                 if (A->parent) {
//                     if (A->parent->left == A) {
//                         A->parent->left = B;
//                     } else {
//                         A->parent->right = B;
//                     }
//                 }
//                 A->parent = B;
//                 if (!B->parent) {
//                     // B is now the root of the tree
//                     *root = B;
//                 }
//                 // Used to indicate where to start updating 
//                 // balance factors of nodes from the path to the root.
//                 start = B;
//             } else if ((A->left == B) && (B->left == C)) {
//                 // Right rotation
//                 A->left = B->right;
//                 if (B->right) {
//                     B->right->parent = A;
//                 }
//                 B->right = A;
//                 B->parent = A->parent;
//                 if (A->parent) {
//                     if (A->parent->left == A) {
//                         A->parent->left = B;
//                     } else {
//                         A->parent->right = B;
//                     }
//                 }
//                 A->parent = B;
//                 if (!B->parent) {
//                     // B is now the root of the tree
//                     *root = B;
//                 }
//                 // Used to indicate where to start updating 
//                 // balance factors of nodes from the path to the root.
//                 start = B;
//             } else if ((A->right == B) && (B->left == C)) {
//                 // Right-left rotation
//                 A->right = C->left;
//                 if (C->left) {
//                     C->left->parent = A;
//                 }
//                 C->left = A;
//                 B->left = C->right;
//                 if (C->right) {
//                     C->right->parent = B;
//                 }
//                 C->right = B;
//                 C->parent = A->parent;
//                 if (A->parent) {
//                     if (A->parent->left == A) {
//                         A->parent->left = C;
//                     } else {
//                         A->parent->right = C;
//                     }
//                 }
//                 A->parent = C;
//                 B->parent = C;
//                 if (!C->parent) {
//                     // C is now the root node
//                     *root = C;
//                 }
//                 // Used to indicate where to start updating 
//                 // balance factors of nodes from the path to the root.
//                 start = C;
//             } else if ((A->left == B) && (B->right == C)) {
//                 // Left-right rotation
//                 A->left = C->right;
//                 if (C->right) {
//                     C->right->parent = A;
//                 }
//                 C->right = A;
//                 B->right = C->left;
//                 if (C->left) {
//                     C->left->parent = B;
//                 }
//                 C->left = B;
//                 C->parent = A->parent;
//                 if (A->parent) {
//                     if (A->parent->left == A) {
//                         A->parent->left = C;
//                     } else {
//                         A->parent->right = C;
//                     }
//                 }
//                 A->parent = C;
//                 B->parent = C;
//                 if (!C->parent) {
//                     // C is now the root node
//                     *root = C;
//                 }
//                 // Used to indicate where to start updating 
//                 // balance factors of nodes from the path to the root.
//                 start = C;
//             }
//             // Update the balance factors of nodes A, B, and C.
//             if (A->left && !A->right) {
//                 A->balance_factor = 1;
//             } else if (!A->left && A->right) {
//                 A->balance_factor = -1;
//             } else {
//                 A->balance_factor = 0;
//             }
//             if (B->left && !B->right) {
//                 B->balance_factor = 1;
//             } else if (!B->left && B->right) {
//                 B->balance_factor = -1;
//             } else {
//                 B->balance_factor = 0;
//             }
//             if (C->left && !C->right) {
//                 C->balance_factor = 1;
//             } else if (!C->left && C->right) {
//                 C->balance_factor = -1;
//             } else {
//                 C->balance_factor = 0;
//             }
//             // At the next loop iteration, update the balance factors
//             // of nodes from start to the root, then find the 1st node
//             // whose balance factor is 2 or -2 and perform another rotation.
//             // If no such node is found, return.
//         }
//     }
// }

void destroy_avl_tree(avl_node* root, bool debug) {
    if (root) {
        // Post-order traversal of AVL tree is used when deleting nodes.
        // Each node is pushed twice because:
        // 1st pop means the node's left subtree has been traversed,
        // and the right subtree should be traversed next.
        // 2nd pop means the node's children have been traversed 
        // and said node should be deleted.
        stack_node* stack = nullptr;
        stack_push(&stack, (stack_val){ .avl_node = root });
        stack_push(&stack, (stack_val){ .avl_node = root });

        avl_node* current = root->left;
        while (stack) {
            while (current) {
                stack_push(&stack, (stack_val){ .avl_node = current });
                stack_push(&stack, (stack_val){ .avl_node = current });
                current = current->left;
            }
            current = stack_peek(&stack).avl_node;
            stack_pop(&stack);
            if (stack && current && (current == stack_peek(&stack).avl_node)) {
                current = current->right;
            } else {
                if (current) {
                    if (debug) {
                        fprintf(stdout, "key = %zu, ", current->data->key);
                        fprintf(stdout, "name = ");
                        print_char_array(current->data->name, current->data->name_len, false);
                        fprintf(stdout, ", name_len = %zu, ", current->data->name_len);
                        fprintf(stdout, "balance_factor = %d\n", current->balance_factor);
                    }
                    destroy_avl_node(current);
                }
                current = nullptr;
            }
        }
    }
}
