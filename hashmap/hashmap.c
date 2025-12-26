#include "hashmap.h"
#include "node.h"
#include "hash.h"
#include <stdlib.h>
#include <string.h>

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
        memset(new.array, 0, max_len * sizeof(hashmap_node*));
        new.array_len = max_len;
    }
    return new;
}

void hashmap_insert(hashmap* map, node_data data, size_t (*hash)(node_data d, size_t m)) {
    if (map && map->array && map->array_len && data.str && data.str_len && hash) {
        size_t target = hash(data, map->array_len);
        hashmap_node* current = map->array[target];
        if (!current) {
            // No collision
            map->array[target] = malloc(sizeof(hashmap_node));
            // Allocation failed
            if (!(map->array[target])) return;
            // Allocation succeeded
            map->array[target]->next = nullptr;
            map->array[target]->data = init_node_data(data);
            if (!(map->array[target]->data)) {
                // Allocation failed
                free(map->array[target]);
                map->array[target] = nullptr;
                return;
            }
            // Allocation succeeded
        } else {
            // Collision
            while (current->next) {
                current = current->next;
            }
            current->next = malloc(sizeof(hashmap_node));
            // Allocation failed
            if (!(current->next)) return;
            // Allocation succeeded
            current->next->next = nullptr;
            current->next->data = init_node_data(data);
            if (!(current->next->data)) {
                // Allocation failed
                free(current->next);
                current->next = nullptr;
                return;
            }
            // Allocation succeeded
        }
    }
}

node_data hashmap_get(hashmap* map, node_data data, size_t (*hash)(node_data d, size_t m), bool (*compare)(node_data a, node_data b)) {
    node_data result = { };
    if (map && map->array && map->array_len && data.str && data.str_len && hash) {
        size_t target = hash(data, map->array_len);
        hashmap_node** dest = &(map->array[target]);
        while (*dest) {
            // If more than one value yields the same hash, 
            // then you will need to traverse the linked list 
            // to find the requested value.
            if (compare(data, *((*dest)->data))) {
                result.str = ((*dest)->data)->str;
                result.str_len = ((*dest)->data)->str_len;
                return result;
            }
            *dest = (*dest)->next;
        }
    }
    return result;
}

void hashmap_remove(hashmap* map, node_data data, size_t (*hash)(node_data d, size_t m), bool (*compare)(node_data a, node_data b)) {
    if (map && map->array && map->array_len && data.str && data.str_len && hash) {
        size_t target = hash(data, map->array_len);
        if (!(map->array[target])) return; // Requested value not found
        hashmap_node* current = map->array[target];
        hashmap_node* parent = current;
        while (current) {
            if (compare(data, *(current->data))) {
                if (parent == current) {
                    // Node for deletion is the first one in the list
                    map->array[target] = current->next;
                    destroy_hashmap_node(current);
                    current = nullptr;
                    return;
                } else {
                    // Node for deletion is not the first one in the list
                    parent->next = current->next;
                    destroy_hashmap_node(current);
                    current = nullptr;
                    return;
                }
            }
            parent = current;
            current = current->next;
        }
        // Requested value not found
    }
}

void destroy_hashmap(hashmap* map) {
    if (map && map->array && map->array_len) {
        for (size_t i = 0; i < map->array_len; ++i) {
            hashmap_node* current = map->array[i];
            while (current) {
                hashmap_node* temp = current;
                current = current->next;
                destroy_hashmap_node(temp);
                temp = nullptr;
            }
            free(map->array);
            map->array = nullptr;
            map->array_len = 0;
        }
    }
    // if (map.array && map.array_len) {
    //     for (size_t i = 0; i < map.array_len; ++i) {
    //         hashmap_node* current = map.array[i];
    //         while (current) {
    //             hashmap_node* temp = current;
    //             current = current->next;
    //             destroy_hashmap_node(temp);
    //             temp = nullptr;
    //         }
    //     }
    //     free(map.array);
    //     map.array_len = 0;
    // }
}
