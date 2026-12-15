/* The test cases of greet.c. The file needs no test framework: every case compares a value with
   the one it expects, and the program exits with 1 when one of them differs. */
#include <stdio.h>
#include <string.h>

#include "greet.h"

static int passed = 0;
static int failed = 0;

static void check_int(const char *what, int got, int expected) {
    if (got == expected) {
        ++passed;
        printf("ok   %s\n", what);
        return;
    }
    ++failed;
    printf("FAIL %s\n", what);
    printf("  expected: %d\n", expected);
    printf("  got:      %d\n", got);
}

static void check_str(const char *what, const char *got, const char *expected) {
    if (strcmp(got, expected) == 0) {
        ++passed;
        printf("ok   %s\n", what);
        return;
    }
    ++failed;
    printf("FAIL %s\n", what);
    printf("  expected: %s\n", expected);
    printf("  got:      %s\n", got);
}

int main(void) {
    check_int("add(2, 3)", add(2, 3), 5);
    check_int("add(-1, 1)", add(-1, 1), 0);
    check_str("greet()", greet(), "hello harmony!");

    printf("%d passed, %d failed\n", passed, failed);
    return failed == 0 ? 0 : 1;
}
