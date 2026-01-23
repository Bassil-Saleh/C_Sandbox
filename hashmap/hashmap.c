#include "hashmap.h"
#include "node.h"
#include "hash.h"
#include "util.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

hashmap_node* init_hashmap_node(node_data data) {
    /* Given a node_data struct <data>,
    ** allocate memory for a hashmap_node struct,
    ** then allocate memory for a node_data struct
    ** (which the hashmap_node struct has a pointer to),
    ** then save the contents of <data> into the allocated node_data struct,
    ** then return a pointer to the allocated hashmap_node.
    ** 
    ** If any step of the process fails, return nullptr. */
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
    /* Given a pointer to a single hashmap_node <node>,
    ** first deallocate the memory which its node_data pointer points to,
    ** then deallocate the memory at the hashmap_node pointer itself. */
    if (node) {
        destroy_node_data(node->data);
        node->data = nullptr;
        free(node);
        node = nullptr;
    }
}

hashmap init_hashmap(size_t max_len) {
    /* Given a maximum length of indices <max_len>,
    ** create a new hashmap struct and allocate memory for it,
    ** then return the new hashmap struct.
    **
    ** If the allocation process fails, return an empty hashmap struct.
    */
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

void hashmap_insert(hashmap* map, node_data data, size_t (*hash)(node_data d, size_t m), bool (*compare)(node_data a, node_data b)) {
    /* Allocate memory for a new hashmap_node struct
    ** (assuming a node with the same data does not exist)
    ** and insert it into the given hashmap struct. */
    if (map && map->array && map->array_len && data.str && data.str_len && hash && compare) {
        size_t target = hash(data, map->array_len);
        hashmap_node* current = map->array[target];
        if (!current) {
            // No collision
            map->array[target] = init_hashmap_node(data);
            // Allocation failed
            if (!(map->array[target])) return;
            // Allocation succeeded
        } else {
            // Collision
            // If there exists a node with the same data,
            // don't insert a duplicate into the hashmap.
            if (compare(data, *(current->data))) {
                return;
            }
            while (current->next) {
                if (compare(data, *(current->data))) {
                    return;
                }
                current = current->next;
            }
            if (compare(data, *(current->data))) {
                return;
            }
            current->next = init_hashmap_node(data);
            // Allocation failed
            if (!(current->next)) return;
            // Allocation succeeded
        }
    }
}

node_data hashmap_get(hashmap* map, node_data data, size_t (*hash)(node_data d, size_t m), bool (*compare)(node_data a, node_data b)) {
    /* Search for a hashmap_node whose node_data contents match <data>,
    ** and if it exists, return a node_data struct of said contents. */
    node_data result = { };
    if (map && map->array && map->array_len && data.str && data.str_len && hash) {
        size_t target = hash(data, map->array_len);
        hashmap_node* dest = map->array[target];
        while (dest) {
            // If more than one value yields the same hash, 
            // then you will need to traverse the linked list 
            // to find the requested value.
            if (compare(data, *(dest->data))) {
                result.str = dest->data->str;
                result.str_len = dest->data->str_len;
            }
            dest = dest->next;
        }
    }
    return result;
}

void hashmap_remove(hashmap* map, node_data data, size_t (*hash)(node_data d, size_t m), bool (*compare)(node_data a, node_data b)) {
    /* Search for a hashmap_node whose node_data contents match <data>,
    ** and if it exists, delete that hashmap_node from <map>. */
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
    /* Deallocate the memory at the given hashmap pointer. */
    if (map && map->array && map->array_len) {
        for (size_t i = 0; i < map->array_len; ++i) {
            hashmap_node* current = map->array[i];
            while (current) {
                hashmap_node* temp = current;
                current = current->next;
                destroy_hashmap_node(temp);
                temp = nullptr;
            }
        }
        free(map->array);
        map->array = nullptr;
        map->array_len = 0;
    }
}

void print_hashmap(hashmap* map) {
    if (map) {
        for (size_t i = 0; i < map->array_len; ++i) {
            hashmap_node* current = map->array[i];
            fprintf(stdout, "%zu: ", i);
            while (current) {
                fprintf(stdout, "\"");
                print_char_array(current->data->str, current->data->str_len, false);
                fprintf(stdout, "\", ");
                current = current->next;
            }
            fprintf(stdout, "\n");
        }
    }
}
