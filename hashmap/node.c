#include "node.h"
#include <stdlib.h>
#include <string.h>

node_data* init_node_data(node_data data) {
    /* Given data (a node_data struct), allocate memory 
    ** for a node_data struct and return a pointer to it,
    ** otherwise return nullptr. */
    node_data* new = nullptr;
    if (data.str && data.str_len) {
        new = malloc(sizeof(node_data));
        // Allocation failed
        if (!new) return new;
        // Allocation succeeded
        new->str = malloc(data.str_len * sizeof(char));
        if (!(new->str)) {
            // Allocation failed
            free(new);
            new = nullptr;
            return new;
        }
        // Allocation succeeded
        memset(new->str, 0, data.str_len);
        for (size_t i = 0; i < data.str_len; ++i) {
            char c = data.str[i];
            if (!c) break;
            new->str[i] = c;
        }
        new->str_len = data.str_len;
    }
    return new;
}

void destroy_node_data(node_data* node) {
    /* Free the memory stored at the given node_data pointer. */
    if (node) {
        free(node->str);
        free(node);
        node = nullptr;
    }
}

bool node_data_matches(node_data a, node_data b) {
    /* Check if two node_data structs have matching contents.
    ** Return true if contents match, otherwise return false.
    ** 
    ** Note that when this function compares for equality, 
    ** it does not take into account whether 
    ** a.str or b.str have the same memory address.
    ** It only cares about the contents of a.str and b.str. */
    bool match = false;
    if (a.str && b.str && a.str_len && b.str_len) {
        // Short-circuit by && means memcmp() won't be called 
        // unless both strings have the same length.
        // memcmp() returns 0 if both strings match up to a.str_len.
        return (a.str_len == b.str_len) && (!memcmp(a.str, b.str, a.str_len));
    }
    return match;
}
