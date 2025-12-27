#ifndef INCLUDE_TEST
#define INCLUDE_TEST 1

#include <stddef.h>

/* Randomly shuffle an array of indices */
void shuffle(size_t*, size_t, bool);

/* Test insertion and deletion */
void test_hashmap1(int argc, char* argv[argc+1], bool);
/* Test insertion, retrieval, then deletion */
void test_hashmap2(int argc, char* argv[argc+1], bool);
/* Test insertion, retrieval, then deletion on a hashmap of a specific size */
void test_hashmap3(int argc, char* argv[argc+1], size_t, bool);
/* Test insertion, retrieval, then deletion on a hashmap of a specific size,
** as well as printing out the hashmap */
void test_hashmap4(int argc, char* argv[argc+1], size_t map_len, bool verbose);

#endif
