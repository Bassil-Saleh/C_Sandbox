#include "tree.h"
#include <stdlib.h>
#include <string.h>

node_data* init_node_data(size_t key, char* name, size_t name_len) {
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
