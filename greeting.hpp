// The greeting of hello.cpp, kept apart from the program so that the test cases in hello_test.cpp
// can call it too.
#pragma once

#include <string>

// The text the program prints.
inline std::string greeting() {
    return "hello harmony!";
}

// The greeting addressed to someone. An empty name gives the plain greeting.
inline std::string greeting_to(const std::string& name) {
    if (name.empty()) {
        return greeting();
    }
    return "hello, " + name + "!";
}
