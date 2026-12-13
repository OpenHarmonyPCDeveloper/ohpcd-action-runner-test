// The test cases of the greeting in greeting.hpp. The file needs no test framework: every case
// compares a value with the one it expects, and the program exits with 1 when one of them differs.
#include <iostream>
#include <string>

#include "greeting.hpp"

namespace {

int passed = 0;
int failed = 0;

void check_equal(const std::string& what, const std::string& got, const std::string& expected) {
    if (got == expected) {
        ++passed;
        std::cout << "ok   " << what << '\n';
        return;
    }
    ++failed;
    std::cout << "FAIL " << what << '\n';
    std::cout << "  expected: " << expected << '\n';
    std::cout << "  got:      " << got << '\n';
}

}  // namespace

int main() {
    check_equal("greeting()", greeting(), "hello harmony!");
    check_equal("greeting_to(\"CI\")", greeting_to("CI"), "hello, CI!");
    check_equal("greeting_to(\"\")", greeting_to(""), "hello harmony!");

    std::cout << passed << " passed, " << failed << " failed" << std::endl;
    return failed == 0 ? 0 : 1;
}
