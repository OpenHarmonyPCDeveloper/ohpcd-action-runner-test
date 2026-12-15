/* hello.c: prints the greeting. Linked with greet.c it is the program that a workflow runs. */
#include <stdio.h>

#include "greet.h"

int main(void) {
    printf("%s\n", greet());
    return 0;
}
