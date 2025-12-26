#include "hashmap.h"
#include "node.h"
#include "hash.h"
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
        new->data = init_node_data(data);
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

void hashmap_insert(hashmap* map, node_data data, size_t (*hash)(node_data d, size_t m)) {
    if (map && map->array && map->array_len && data.str && data.str_len && hash) {
        size_t target = hash(data, map->array_len);
        hashmap_node** dest = &(map->array[target]);
        while (*dest) {
            // If there is a collision, then a new node should 
            // be added to the end of the linked list
            *dest = (*dest)->next;
        }
        *dest = malloc(sizeof(hashmap_node));
        // Allocation failed
        if (!(*dest)) return;
        // Allocation succeeded
        (*dest)->next = nullptr;
        (*dest)->data = init_node_data(data);
        if (!((*dest)->data)) {
            // Allocation failed
            free(*dest);
            *dest = nullptr;
            return;
        }
        // Allocation succeeded
    }
}
