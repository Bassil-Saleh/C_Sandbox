#include "hash.h"

size_t polynomial_rolling_hash(node_data data, size_t max_index) {
    /* Given a node_data struct <data> and a maximum index 
    ** to a hashmap <max_index>, calculate a hash value by 
    ** the polynomial rolling hash method and return it. */
    size_t hash = 0;
    // This prime number p was chosen since 
    // it is close to the number of unique values 
    // a single byte can hold (256 unique values)
    if (data.str && data.str_len && max_index) {
        size_t p = 257;
        size_t power_of_p = 1;
        for (size_t i = 0; i < data.str_len; ++i) {
            hash += ((data.str[i] * power_of_p) % max_index);
            hash %= max_index;
            power_of_p *= (p % max_index);
            power_of_p %= max_index;
        }
    }
    return hash;
}
