#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "tree.h"
#include "stack.h"
#include "util.h"

node_data* init_node_data(avl_node_key key, char* name, size_t name_len) {
    /* Helper function used by init_avl_node.
    ** Initialize internal data for an AVL tree node (key, name, etc.). */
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
    /* Helper function used by destroy_avl_node.
    ** Destroy internal data used by an AVL node (name, key, etc.)
    ** before destroy_avl_node deallocates other data such as
    ** pointers to other nodes and its balance factor. */
    if (data) {
        free(data->name);
        free(data);
    }
}

avl_node* init_avl_node(node_data data) {
    /* Helper function used by avl_tree_insert.
    ** Initialize a new AVL node so it can be inserted into an AVL tree. */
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
    /* Helper function used by avl_tree_delete_node.
    ** First deallocate internal data stored
    ** by an AVL node (key, name, etc.), then
    ** deallocate other data such as pointers
    ** to other nodes and its balance factor. */
    if (node) {
        destroy_node_data(node->data);
        free(node);
    }
}

avl_node* avl_tree_rotate(avl_node** root, avl_node* A, avl_node* B, avl_node* C) {
    /* Helper function used by avl_tree_insert, avl_tree_delete_node.
    ** Rotate 3 nodes in an AVL tree and update the tree's root if necessary. */
    avl_node* subtree_root = nullptr;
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
            subtree_root = B;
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
            subtree_root = B;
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
            subtree_root = C;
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
            subtree_root = C;
        }
    }
    return subtree_root;
}

void avl_tree_insert(avl_node** root, node_data data) {
    /* Insert a single node into an AVL tree,
    ** update its ancestors where necessary,
    ** and if necessary, perform an appropriate rotation. */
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
        // Used to indicate where to start
        // updating balance factors after insertion.
        // Note that start begins at the inserted node
        // because the way balance factors are updated
        // depends on whether the ancestor's child
        // (on the path from the inserted node to the root node)
        // is a left child or right child.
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
                    current->parent->balance_factor++;
                    if (current->parent->balance_factor == 0) {
                        // The height increased caused by current
                        // has been absorbed by its parent,
                        // which means the height of the
                        // parent's ancestors hasn't changed.
                        return;
                    }
                } else {
                    // Current is the right child of parent
                    current->parent->balance_factor--;
                    if (current->parent->balance_factor == 0) {
                        // The height increased caused by current
                        // has been absorbed by its parent,
                        // which means the height of the
                        // parent's ancestors hasn't changed.
                        return;
                    }
                }
                if (
                    (current->parent->balance_factor == 2) ||
                    (current->parent->balance_factor == -2)
                ) {
                    // Choose nodes A, B, and C then perform a rotation
                    avl_node* A = current->parent;
                    avl_node* B = (A->balance_factor == 2) ? A->left : A->right;
                    // You need at least 3 nodes in the tree in order to do a rotation
                    if (!B) return;
                    if (
                        ((A->balance_factor == -2) && (B->balance_factor <= 0)) ||
                        ((A->balance_factor ==  2) && (B->balance_factor >= 0))
                    ) {
                        // Single rotation
                        avl_node* C = (A->balance_factor == 2) ? B->left : B->right;
                        // You need at least 3 nodes in the tree in order to do a rotation
                        if (!C) return;
                        avl_tree_rotate(root, A, B, C);
                        if (A->balance_factor == -2) {
                            // Left rotation
                            if (B->balance_factor == 0) {
                                // A's right subtree became higher than its left subtree,
                                // and B's left subtree became higher than its right subtree.
                                A->balance_factor = -1;
                                B->balance_factor = 1;
                            } else {
                                // A's subtrees now both have the same height,
                                // and B's subtrees now both have the same height.
                                A->balance_factor = 0;
                                B->balance_factor = 0;
                            }
                        } else {
                            // Right rotation
                            if (B->balance_factor == 0) {
                                // A's left subtree became higher than its right subtree,
                                // and B's right subtree became higher than its left subtree.
                                A->balance_factor = 1;
                                B->balance_factor = -1;
                            } else {
                                // A's subtrees now both have the same height,
                                // and B's subtrees now both have the same height.
                                A->balance_factor = 0;
                                B->balance_factor = 0;
                            }
                        }
                        // After a rotation, the tree's height does not change,
                        // which means we don't update the ancestors.
                        return;
                    }
                    // Double rotation
                    avl_node* C = (B->balance_factor == 1) ? B->left : B->right;
                    // You need at least 3 nodes in the tree in order to do a rotation
                    if (!C) return;
                    avl_tree_rotate(root, A, B, C);
                    if (B->balance_factor == 1) {
                        // Right-left rotation
                        if (C->balance_factor > 0) {
                            // A's subtrees now both have the same height,
                            // and B's right subtree is now higher than its left subtree.
                            A->balance_factor = 0;
                            B->balance_factor = -1;
                        } else if (C->balance_factor < 0) {
                            // A's right subtree is now shorter than its left subtree,
                            // and B's subtrees now both have the same height.
                            A->balance_factor = 1;
                            B->balance_factor = 0;
                        } else {
                            // A's subtrees now both have the same height,
                            // and B's subtrees now both have the same height.
                            A->balance_factor = 0;
                            B->balance_factor = 0;
                        }
                    } else {
                        // Left-right rotation
                        if (C->balance_factor > 0) {
                            // A's left subtree is now shorter than its right subtree,
                            // and B's subtrees now both have the same height.
                            A->balance_factor = -1;
                            B->balance_factor = 0;
                        } else if (C->balance_factor < 0) {
                            // A's subtrees now both have the same height,
                            // and B's right subtree is now shorter than its left subtree.
                            A->balance_factor = 0;
                            B->balance_factor = 1;
                        } else {
                            // A's subtrees now both have the same height,
                            // and B's subtrees now both have the same height.
                            A->balance_factor = 0;
                            B->balance_factor = 0;
                        }
                    }

                    C->balance_factor = 0;
                    // After a rotation, the tree's height does not change,
                    // which means we don't update the ancestors.
                    return;
                }
            }
            current = current->parent;
        }
    }
}

node_data avl_tree_get(avl_node* root, avl_node_key key, bool debug) {
    /* Given a key and the root of an AVL tree,
    ** search the tree for a node with said key,
    ** and if it exists, retrieve internal data
    ** held by the AVL node (key, name, etc.).
    ** (except data such as pointers to other nodes). */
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
                if (debug) {
                    fprintf(stdout, "Found node with balance factor = %d\n", current->balance_factor);
                }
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
    /* Given a key and the root of an AVL tree,
    ** search the tree for a node with said key,
    ** and if it exists, delete said node from the tree,
    ** update its ancestors where necessary,
    ** and if necessary, perform appropriate rotation(s). */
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
        // Target found
        if (debug) {
            fprintf(stdout, "Found node: key = %zu, ", target->data->key);
            fprintf(stdout, "name = ");
            print_char_array(target->data->name, target->data->name_len, false);
            fprintf(stdout, ", name_len = %zu, ", target->data->name_len);
            fprintf(stdout, "balance_factor = %d\n", target->balance_factor);
        }
        // Used to indicate where to start updating
        // balance factors after deleting a node.
        avl_node* start = nullptr;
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
                // Target is not the root node.
                // Update the parent's balance factor,
                // disconnect the parent from the target,
                // then delete the target.
                if (target->parent->left == target) {
                    // The parent's left subtree shrank
                    start->balance_factor--;
                    target->parent->left = nullptr;
                } else {
                    // The parent's right subtree shrank
                    start->balance_factor++;
                    target->parent->right = nullptr;
                }
                destroy_avl_node(target);
            }
        } else if (target->left && !target->right) {
            // 2a. Target has just a left child
            // Starting from the child, update the balance factors.
            start = target->left;
            // Since the child will be in the same position as target,
            // update the child's balance factor relative
            // to the target's current balance factor.
            start->balance_factor = target->balance_factor;
            // When you get rid of target, the left subtree shrinks.
            start->balance_factor--;
            target->left->parent = target->parent;
            if (!target->parent) {
                // Target is the root node
                *root = target->left;
            } else {
                // Target has a parent.
                // Disconnect the target from the tree
                // and replace it with its child.
                if (target->parent->left == target) {
                    target->parent->left = target->left;
                } else {
                    target->parent->right = target->left;
                }
            }
            destroy_avl_node(target);
        } else if (!target->left && target->right) {
            // 2b. Target has just a right child
            start = target->right;
            // Since the child will be in the same position as target,
            // the child's balance factor should be updated
            // relative to the target's current balance factor.
            start->balance_factor = target->balance_factor;
            // When you get rid of target, the right subtree shrinks.
            start->balance_factor++;
            target->right->parent = target->parent;
            if (!target->parent) {
                // Target is the root node
                *root = target->right;
            } else {
                // Target has a parent.
                // Disconnect the target from the tree
                // and replace it with its child.
                if (target->parent->left == target) {
                    target->parent->left = target->right;
                } else {
                    target->parent->right = target->right;
                }
            }
            destroy_avl_node(target);
        } else {
            // 3. Target has two children
            // Find the deepest leftmost node in the target's right subtree
            avl_node* smallest = target->right;
            while (smallest->left) {
                smallest = smallest->left;
            }
            // After replacing target with smallest:
            // 1. If the parent of smallest is target,
            // then the nodes from smallest and its ancestors
            // need their balance factors updated.
            // 2. If the parent of smallest is not target,
            // then the nodes from smallest's parent and its ancestors
            // need their balance factors updated.
            if (!target->parent) {
                // Target is the root node
                if (smallest->parent == target) {
                    // The deepest leftmost node happens to be the target's right child.
                    // Update the balance factor of the deepest leftmost node,
                    // then disconnect it from target, then delete target.
                    start = smallest;
                    // The deepest leftmost node's balance factor gets updated
                    // with respect to the target node's balance factor
                    // because the deepest leftmost node is going to be
                    // placed at the same position in the tree as the target node.
                    smallest->balance_factor = target->balance_factor;
                    // The root's right subtree shrank
                    start->balance_factor++;
                    // Disconnect target from the tree,
                    // put the deepest leftmost node in its place,
                    // and then destroy target.
                    smallest->parent = target->parent;
                    smallest->left = target->left;
                    target->left->parent = smallest;
                    *root = smallest;
                    destroy_avl_node(target);
                } else {
                    // The deepest leftmost node is not the target's right child.
                    // Update the balance factor of the deepest leftmost node's parent,
                    // attach said parent to the deepest leftmost node's child,
                    // attach the deepest leftmost node to the target's children and parent,
                    // disconnect the target from the tree, then delete the target.
                    start = smallest->parent;
                    // The left subtree of the deepest leftmost node's parent shrank
                    start->balance_factor--;
                    // The deepest leftmost node's balance factor gets updated
                    // with respect to the target node's balance factor
                    // because the deepest leftmost node is going to be
                    // placed at the same position in the tree as the target node.
                    smallest->balance_factor = target->balance_factor;
                    // Disconnect target from the tree,
                    // put the deepest leftmost node in its place,
                    // and then destroy target.
                    avl_node* parent_of_smallest = smallest->parent;
                    smallest->parent = target->parent;
                    // Connect the deepest leftmost node's parent
                    // to the deepest leftmost node's right child.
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
                }
            } else {
                // Target has a parent
                if (target->parent->left == target) {
                    target->parent->left = smallest;
                } else {
                    target->parent->right = smallest;
                }
                if (smallest->parent == target) {
                    // The deepest leftmost node happens to be the target's right child.
                    // Update the balance factor of the deepest leftmost node,
                    // connect it to the target's children and parent,
                    // then disconnect it from target, then delete target.
                    start = smallest;
                    // The deepest leftmost node's balance factor gets updated
                    // with respect to the target node's balance factor
                    // because the deepest leftmost node is going to be
                    // placed at the same position in the tree as the target node.
                    smallest->balance_factor = target->balance_factor;
                    // The right subtree of the target shrank
                    smallest->balance_factor++;
                    // Disconnect target from the tree,
                    // put the deepest leftmost node in its place,
                    // and then destroy target.
                    smallest->parent = target->parent;
                    smallest->left = target->left;
                    target->left->parent = smallest;
                    destroy_avl_node(target);
                } else {
                    // The deepest leftmost node is not the target's right child.
                    // Update the balance factor of the deepest leftmost node's parent,
                    // attach said parent to the deepest leftmost node's child,
                    // attach the deepest leftmost node to the target's children and parent,
                    // disconnect the target from the tree, then delete the target.
                    start = smallest->parent;
                    // The left subtree of the deepest leftmost node's parent shrank
                    start->balance_factor--;
                    // The deepest leftmost node's balance factor gets updated
                    // with respect to the target node's balance factor
                    // because the deepest leftmost node is going to be
                    // placed at the same position in the tree as the target node.
                    smallest->balance_factor = target->balance_factor;
                    // Disconnect target from the tree,
                    // put the deepest leftmost node in its place,
                    // and then destroy target.
                    avl_node* parent_of_smallest = smallest->parent;
                    smallest->parent = target->parent;
                    smallest->left = target->left;
                    target->left->parent = smallest;
                    // Connect the deepest leftmost node's parent
                    // to the deepest leftmost node's right child.
                    parent_of_smallest->left = smallest->right;
                    if (smallest->right) {
                        smallest->right->parent = parent_of_smallest;
                    }
                    smallest->right = target->right;
                    target->right->parent = smallest;
                    destroy_avl_node(target);
                }
            }
        }
        // Rebalance the tree after deleting target.
        if (!start) return;
        avl_node* current = start;
        avl_node* prev = nullptr;
        while (current) {
            if (prev) {
                // Before the 1st iteration, the balance factor at current
                // was already updated after target was removed from the
                // tree and destroyed.
                // From the next iteration onward, prev should have a non-null value
                // which should be either the left or right child of current.
                if (prev == current->left) {
                    // The left subtree of current shrank
                    current->balance_factor--;
                } else {
                    // The right subtree of current shrank
                    current->balance_factor++;
                }
            }
            if ((current->balance_factor == 1) || (current->balance_factor == -1)) {
                // This implies that the balance factor of current was previously 0,
                // which means that if it becomes +1 or -1, the height of
                // the subtree rooted at current did not change,
                // which means we shouldn't update its ancestor's balance factors.
                break;
            }
            if (current->balance_factor == 0) {
                // This implies that the balance factor of current was previously either +1 or -1,
                // which means that the height of the subtree rooted at current decreased,
                // which means we need to update the balance factors of current's ancestors.
                prev = current;
                current = current->parent;
                continue;
            }
            // current->balance_factor > 1 or current->balance_factor < -1.
            // This means it needs to be rebalanced.
            avl_node* A = current;
            avl_node* B = (A->balance_factor == 2) ? A->left : A->right;

            // You need at least 3 nodes in the tree in order to do a rotation.
            if (!B) break;
            if (!B->left && !B->right) break;

            // Single rotation
            if (((A->balance_factor == 2) && (B->balance_factor >= 0)) || ((A->balance_factor == -2) && (B->balance_factor <= 0))) {
                avl_node* C = (A->balance_factor == 2) ? B->left : B->right;
                // You need at least 3 nodes in the tree in order to do a rotation.
                if (!C) break;
                avl_node* subtree_root = avl_tree_rotate(root, A, B, C);
                // You need the subtree's root in order to continue updating balance factors.
                if (!subtree_root) break;

                if (B->balance_factor == 0) {
                    // B's subtrees both had the same height before the rotation.
                    if (A->balance_factor == 2) {
                        // Right rotation occured.
                        // A's left subtree became higher than its right subtree,
                        // and B's right subtree became higher than its left subtree.
                        A->balance_factor = 1;
                        B->balance_factor = -1;
                    } else {
                        // Left rotation occured.
                        // A's right subtree became higher than its left subtree,
                        // and B's left subtree became higher than its right subtree.
                        A->balance_factor = -1;
                        B->balance_factor = 1;
                    }
                    // The height of the subtree rooted at B did not change
                    // after the rotation, so B's ancestors should not have
                    // their balance factors updated.
                    break;
                }
                // B's subtree's did not have the same height before the rotation,
                // which means the height of the subtree rooted at B has changed
                // after the rotation, so we need to continue updating B's ancestors.
                A->balance_factor = 0;
                B->balance_factor = 0;

                prev = subtree_root;
                current = subtree_root->parent;
                continue;
            }
            // Double rotation
            avl_node* C = (B->balance_factor == 1) ? B->left : B->right;
            // You need at least 3 nodes in the tree in order to do a rotation.
            if (!C) break;

            avl_node* subtree_root = avl_tree_rotate(root, A, B, C);
            // We can't update the ancestors of the subtree without this pointer.
            if (!subtree_root) break;

            if (B->balance_factor == 1) {
                // Right-left rotation occured.
                if (C->balance_factor == 0) {
                    // C's subtrees were both the same height before the rotation.
                    // After the rotation, A's subtrees now both have the same height,
                    // and B's subtrees now both have the same height.
                    A->balance_factor = 0;
                    B->balance_factor = 0;
                } else if (C->balance_factor == 1) {
                    // C's left subtree was higher than its right subtree before the rotation.
                    // After the rotation, A's subtrees now both have the same height,
                    // and B's right subtree is now taller than its left subtree.
                    A->balance_factor = 0;
                    B->balance_factor = -1;
                } else {
                    // C's right subtree was higher than its left subtree before the rotation.
                    // After the rotation, A's right subtree became shorter than its left subtree,
                    // and B's subtrees now both have the same height.
                    A->balance_factor = 1;
                    B->balance_factor = 0;
                }
            } else {
                // Left-right rotation occured.
                if (C->balance_factor == 0) {
                    // C's subtrees both had the same height before the rotation.
                    // After the rotation, A's subtrees now both have the same height,
                    // and B's subtrees now both have the same height.
                    A->balance_factor = 0;
                    B->balance_factor = 0;
                } else if (C->balance_factor == 1) {
                    // C's left subtree was higher than its right subtree before the rotation.
                    // After the rotation, A's left subtree became shorter than its right subtree,
                    // and B's subtrees now both have the same height.
                    A->balance_factor = -1;
                    B->balance_factor = 0;
                } else {
                    // C's right subtree was higher than its left subtree before the rotation.
                    // After the rotation, A's subtrees now both have the same height,
                    // and B's right subtree became shorter than its left subtree.
                    A->balance_factor = 0;
                    B->balance_factor = 1;
                }
            }
            // The height of the subtree decreased,
            // so we need to keep updating C's ancestors.
            C->balance_factor = 0;

            prev = subtree_root;
            current = subtree_root->parent;
        }
    }
}

void destroy_avl_tree(avl_node* root, bool debug) {
    /* Given the root of an AVL tree,
    ** deallocate the entire tree and all its data. */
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
