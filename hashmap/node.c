#include "node.h"
#include <stdlib.h>
#include <string.h>

node_data* init_node_data(node_data data) {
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

// node_data* init_node_data(char* str, size_t str_len) {
//     node_data* new = nullptr;
//     if (str && str_len) {
//         new = malloc(sizeof(node_data));
//         // Allocation failed
//         if (!new) return new;
//         // Allocation succeeded
//         new->str = malloc(str_len * sizeof(char));
//         if (!(new->str)) {
//             // Allocation failed
//             free(new);
//             new = nullptr;
//             return new;
//         }
//         // Allocation succeeded
//         memset(new->str, 0, str_len);
//         for (size_t i = 0; i < str_len; ++i) {
//             char c = str[i];
//             if (!c) break;
//             new->str[i] = c;
//         }
//         new->str_len = str_len;
//     }
//     return new;
// }

void destroy_node_data(node_data* node) {
    if (node) {
        free(node->str);
        free(node);
        node = nullptr;
    }
}

bool node_data_matches(node_data a, node_data b) {
    bool match = false;
    if (a.str && b.str && a.str_len && b.str_len) {
        // Short-circuit by && means memcmp() won't be called 
        // unless both strings have the same length.
        // memcmp() returns 0 if both strings match up to a.str_len.
        return (a.str_len == b.str_len) && (!memcmp(a.str, b.str, a.str_len));
    }
    return match;
}
