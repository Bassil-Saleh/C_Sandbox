#include <stdio.h>
#include <stdlib.h>

#include "tree.h"
#include "util.h"

int main(int argc, [[maybe_unused]] char* argv[argc+1]) {
    char A[] = "a";
    char B[] = "b";
    char C[] = "c";
    size_t A_len = sizeof(A) / sizeof(A[0]);
    size_t B_len = sizeof(B) / sizeof(B[0]);
    size_t C_len = sizeof(C) / sizeof(C[0]);
    size_t A_key = 7;
    size_t B_key = 5;
    size_t C_key = 9;

    node_data A_data = {
        .key = A_key,
        .name = A,
        .name_len = A_len,
    };
    node_data B_data = {
        .key = B_key,
        .name = B,
        .name_len = B_len,
    };
    node_data C_data = {
        .key = C_key,
        .name = C,
        .name_len = C_len,
    };

    avl_node* root = init_avl_node(A_data);
    avl_tree_insert(root, B_data);
    avl_tree_insert(root, C_data);

    if (root->left && root->left->data) {
        fprintf(stdout, "key = %zu, ", root->left->data->key);
        fprintf(stdout, "name = ");
        print_char_array(root->left->data->name, root->left->data->name_len, false);
        fprintf(stdout, ", name_len = %zu\n", root->left->data->name_len);
    }
    if (root->right && root->right->data) {
        fprintf(stdout, "key = %zu, ", root->right->data->key);
        fprintf(stdout, "name = ");
        print_char_array(root->right->data->name, root->right->data->name_len, false);
        fprintf(stdout, ", name_len = %zu\n", root->right->data->name_len);
    }
    if (root && root->data) {
        fprintf(stdout, "key = %zu, ", root->data->key);
        fprintf(stdout, "name = ");
        print_char_array(root->data->name, root->data->name_len, false);
        fprintf(stdout, ", name_len = %zu\n", root->data->name_len);
    }

    // destroy_avl_node(root->left);
    // destroy_avl_node(root->right);
    // destroy_avl_node(root);
    destroy_avl_tree(root);

    return EXIT_SUCCESS;
}
