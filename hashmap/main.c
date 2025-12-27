#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "node.h"
#include "hashmap.h"
#include "hash.h"
#include "test.h"

int main(int argc, char* argv[argc+1]) {
    if (argc <= 1) {
        fprintf(stderr, "Usage: %s <str_1> <str_2> ... <str_n>\n", argv[0]);
        fprintf(stderr, "Where <str_i> is the i-th word you want to insert into a hashmap for 1 <= i <= n\n");
        return EXIT_FAILURE;
    }
    // test_hashmap1(argc, argv, false);
    // test_hashmap2(argc, argv, false);
    // test_hashmap3(argc, argv, 5, false);
    test_hashmap4(argc, argv, 50, false);

    return EXIT_SUCCESS;
}
