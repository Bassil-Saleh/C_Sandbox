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

avl_node* avl_tree_rotate(avl_node** root, avl_node* A, avl_node* B, avl_node* C) {
    avl_node* new_start = nullptr;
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
            new_start = B->parent;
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
            new_start = B->parent;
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
            new_start = C->parent;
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
            new_start = C->parent;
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
    return new_start;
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

node_data avl_tree_get(avl_node* root, avl_node_key key, bool debug) {
    node_data result = { };
    size_t num_traversed = 0;
    if (root && key) {
        avl_node* current = root;
        while (current) {
            if (key < current->data->key) {
                num_traversed++;
                current = current->left;
            } else if (key > current->data->key) {
                num_traversed++;
                current = current->right;
            } else {
                result = *current->data;
                break;
            }
        }
    }
    if (debug) {
        fprintf(stdout, "# of traversed nodes: %zu\n", num_traversed);
    }
    return result;
}

void avl_tree_delete_node(avl_node** root, avl_node_key key, bool debug) {
    // TODO: implement rebalancing after node deletion
    if (root && *root && key) {
        avl_node* target = *root;
        while (target) {
            if (key < target->data->key) {
                target = target->left;
            } else if (key > target->data->key) {
                target = target->right;
            } else {
                // Target found; delete it
                break;
            }
        }
        // Target not found
        if (!target) {
            if (debug) {
                fprintf(stdout, "Node with key %zu not found.\n", key);
            }
            return;
        }
        // Target found:
        if (debug) {
            fprintf(stdout, "Found node: key = %zu, ", target->data->key);
            fprintf(stdout, "name = ");
            print_char_array(target->data->name, target->data->name_len, false);
            fprintf(stdout, ", name_len = %zu, ", target->data->name_len);
            fprintf(stdout, "balance_factor = %d\n", target->balance_factor);
        }
        // Used to indicate where to start updating balance factors after deleting a node.
        avl_node* start = nullptr;
        // Used to keep track of whether the node being updated was either a left child or a right child.
        bool is_left_child = false;
        if (!target->left && !target->right) {
            // 1. Target has no children
            start = target->parent;
            if (!target->parent) {
                // Target is the root node
                destroy_avl_node(target);
                *root = nullptr;
                // There's nothing in the tree to rebalance
                return;
            } else {
                // Target is not the root node
                if (target->parent->left == target) {
                    is_left_child = true;
                    target->parent->left = nullptr;
                } else {
                    is_left_child = false;
                    target->parent->right = nullptr;
                }
                destroy_avl_node(target);
            }
            // TODO: implement rebalancing after node deletion
        } else if (target->left && !target->right) {
            // 2a. Target has just a left child
            start = target->parent;
            target->left->parent = target->parent;
            if (!target->parent) {
                // Target is the root node
                *root = target->left;
                destroy_avl_node(target);
                // Target has no ancestors to rebalance
                return;
            } else {
                // Target has a parent
                if (target->parent->left == target) {
                    is_left_child = true;
                    target->parent->left = target->left;
                } else {
                    is_left_child = false;
                    target->parent->right = target->left;
                }
            }
            destroy_avl_node(target);
            // TODO: implement rebalancing after node deletion
        } else if (!target->left && target->right) {
            // 2b. Target has just a right child
            start = target->parent;
            target->right->parent = target->parent;
            if (!target->parent) {
                // Target is the root node
                *root = target->right;
                destroy_avl_node(target);
                // Target has no ancestors to rebalance
                return;
            } else {
                // Target has a parent
                if (target->parent->left == target) {
                    is_left_child = true;
                    target->parent->left = target->right;
                } else {
                    is_left_child = false;
                    target->parent->right = target->right;
                }
            }
            destroy_avl_node(target);
            // TODO: implement rebalancing after node deletion
        } else {
            // 3. Target has two children
            // Find the deepest leftmost node in the target's right subtree
            avl_node* smallest = target->right;
            while (smallest->left) {
                smallest = smallest->left;
            }
            // After replacing target with smallest:
            // 1. If the parent of smallest is target, then the nodes from smallest and its ancestors need their balance factors updated.
            // 2. If the parent of smallest is not target, then the nodes from smallest's parent and its ancestors need their balance factors updated.
            // In either case, is_left_child = true since it is the deepest leftmost node of a subtree.
            if (!target->parent) {
                // Target is the root node
                if (smallest->parent == target) {
                    // The deepest leftmost node happens to be the target's right child
                    start = smallest;
                    is_left_child = true;
                    smallest->parent = target->parent;
                    smallest->left = target->left;
                    target->left->parent = smallest;
                    *root = smallest;
                    destroy_avl_node(target);
                    // TODO: implement rebalancing after node deletion
                } else {
                    // The deepest leftmost node is not the target's right child
                    start = smallest->parent;
                    is_left_child = true;
                    avl_node* parent_of_smallest = smallest->parent;
                    smallest->parent = target->parent;
                    parent_of_smallest->left = smallest->right;
                    if (smallest->right) {
                        smallest->right->parent = parent_of_smallest;
                    }
                    smallest->left = target->left;
                    target->left->parent = smallest;
                    smallest->right = target->right;
                    target->right->parent = smallest;
                    *root = smallest;
                    destroy_avl_node(target);
                    // TODO: implement rebalancing after node deletion
                }
            } else {
                // Target has a parent
                if (target->parent->left == target) {
                    target->parent->left = smallest;
                } else {
                    target->parent->right = smallest;
                }
                if (smallest->parent == target) {
                    // The deepest leftmost node happens to be the target's right child
                    start = smallest;
                    is_left_child = true;
                    smallest->parent = target->parent;
                    smallest->left = target->left;
                    target->left->parent = smallest;
                    destroy_avl_node(target);
                    // TODO: implement rebalancing after node deletion
                } else {
                    // The deepest leftmost node is not the target's right child
                    start = smallest->parent;
                    is_left_child = true;
                    avl_node* parent_of_smallest = smallest->parent;
                    smallest->parent = target->parent;
                    smallest->left = target->left;
                    target->left->parent = smallest;
                    //
                    parent_of_smallest->left = smallest->right;
                    if (smallest->right) {
                        smallest->right->parent = parent_of_smallest;
                    }
                    smallest->right = target->right;
                    target->right->parent = smallest;
                    destroy_avl_node(target);
                    // TODO: implement rebalancing after node deletion
                }
            }
            // TODO: implement rebalancing after node deletion
            if (!start) return;
            avl_node* current = start;
            while (current) {
                if (is_left_child) {
                    if (!current->balance_factor) {
                        // The height decreased caused by deleting
                        // the target node is absorbed at its parent,
                        // so don't update the other nodes' balance factors.
                        current->balance_factor--;
                        return;
                    }
                    current->balance_factor--;
                } else {
                    if (!current->balance_factor) {
                        // The height decreased caused by deleting
                        // the target node is absorbed at its parent,
                        // so don't update the other nodes' balance factors.
                        current->balance_factor++;
                        return;
                    }
                    current->balance_factor++;
                }
                if ((current->balance_factor <= -2) || (current->balance_factor >= 2)) {
                    // Find nodes A, B, and C, perform a rotation,
                    // update A, B, and C's balance factors,
                    // then update the balance factors of
                    // the ancestors of A, B, and C.
                    avl_node* A = current;
                    avl_node* B = nullptr;
                    avl_node* C = nullptr;
                    if (!A->left && !A->right) return;
                    // Pick B using a child from A
                    if (A->left && !A->right) {
                        B = A->left;
                    } else if (!A->left && A->right) {
                        B = A->right;
                    } else {
                        // Pick the taller child of the two
                        int left_bf = A->left->balance_factor;
                        int right_bf = A->right->balance_factor;
                        if (left_bf < 0) left_bf = -left_bf;
                        if (right_bf < 0) right_bf = -right_bf;
                        if (left_bf > right_bf) {
                            B = A->left;
                        } else {
                            B = A->right;
                        }
                    }
                    if (!B || (!B->left && !B->right)) return;
                    // Pick C using a child from B
                    if (B->left && !B->right) {
                        C = B->left;
                    } else if (!B->left && B->right) {
                        C = B->right;
                    } else {
                        // Pick the taller child of the two
                        int left_bf = B->left->balance_factor;
                        int right_bf = B->right->balance_factor;
                        if (left_bf < 0) left_bf = -left_bf;
                        if (right_bf < 0) right_bf = -right_bf;
                        if (left_bf > right_bf) {
                            C = B->left;
                        } else {
                            C = B->right;
                        }
                    }
                    // Perform the appropriate rotation (and update
                    // the tree's root if necessary), updating
                    // A, B, and C's balance factors after rotating.
                    current = avl_tree_rotate(root, A, B, C);
                    // No more ancestors to rebalance
                    if (!current) return;
                }
                if (current->parent) {
                    if (current->parent->left == current) {
                        is_left_child = true;
                    } else {
                        is_left_child = false;
                    }
                }
                current = current->parent;
            }
        }
    }
}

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
