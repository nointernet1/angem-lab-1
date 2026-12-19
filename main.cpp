#include "Menu.h"
#include <cstdlib>
#include <exception>
#include <iostream>

int main() {
#ifdef _WIN32
    std::system("chcp 65001 > nul");
#endif

    try {
        runMenu();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
