#ifndef INCLUDE_HASH
#define INCLUDE_HASH 1

#include <stddef.h>
#include "node.h"

/* Calculate a hash from a node_data struct using the polynomial rolling hash method. */
size_t polynomial_rolling_hash(node_data, size_t);

#endif
