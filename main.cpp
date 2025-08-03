#include "librarySystem.h"
#include <iostream>

const std::string DIRECTORY = ".";

int main() {
    try {
        LibrarySystem system(DIRECTORY);
        system.system();
    } 
    catch (const std::exception& ex) {
        std::cerr << "Fatal error: " << ex.what() << std::endl;
    }

    return 0;
}