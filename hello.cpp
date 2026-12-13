// Hello Harmony in C++. The workflows in .github/workflows compile this file on the runner and run
// the program there. The text comes from greeting.hpp, which hello_test.cpp checks.
#include <iostream>

#include "greeting.hpp"

int main() {
    std::cout << greeting() << std::endl;
    return 0;
}
