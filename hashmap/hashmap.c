#include "hashmap.h"
#include "node.h"
#include <stdlib.h>

hashmap_node* init_hashmap_node(node_data data) {
    hashmap_node* new = nullptr;
    if (data.str && data.str_len) {
        new = malloc(sizeof(hashmap_node));
        // Allocation failed
        if (!new) return new;
        // Allocation succeeded
        new->data = nullptr;
        new->next = nullptr;
        new->data = init_node_data(data.str, data.str_len);
        if (!(new->data)) {
            // Allocation failed
            free(new);
            new = nullptr;
            return new;
        }
        // Allocation succeeded
    }
    return new;
}

void destroy_hashmap_node(hashmap_node* node) {
    if (node) {
        destroy_node_data(node->data);
        node->data = nullptr;
        free(node);
        node = nullptr;
    }
}

hashmap init_hashmap(size_t max_len) {
    hashmap new = { };
    if (max_len) {
        new.array = malloc(max_len * sizeof(hashmap_node*));
        // Allocation failed
        if (!new.array) return new;
        // Allocation succeeded
        new.array_len = max_len;
    }
    return new;
}
