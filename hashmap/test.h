#ifndef INCLUDE_TEST
#define INCLUDE_TEST 1

#include <stddef.h>

/* Randomly shuffle an array of indices */
void shuffle(size_t*, size_t, bool);

/* Test insertion and deletion */
void test_hashmap1(int argc, char* argv[argc+1], bool);
/* Test insertion, retrieval, then deletion */
void test_hashmap2(int argc, char* argv[argc+1], bool);
/* Test insertion, retrieval, then deletion on a hashmap of a specific size*/
void test_hashmap3(int argc, char* argv[argc+1], size_t, bool);
/* When you aren't sure if a char array is null-terminated */
void print_char_array(char*, size_t);

#endif
