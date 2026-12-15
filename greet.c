/* greet.c: the minimal C program, without main(). It is linked into the program and into its tests. */
#include "greet.h"

const char *greet(void) {
    return "hello harmony!";
}

int add(int a, int b) {
    return a + b;
}
