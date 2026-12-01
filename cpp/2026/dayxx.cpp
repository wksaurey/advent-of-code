#include <iostream>
#include "util/io.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cerr << "Missing input arg" << std::endl;
        return 1;
    }
    std::string filename = argv[1];
    auto lines = readLines(filename);

    if (lines.empty()) {
        std::cerr << "Error opening the file or file is empty!" << std::endl;
        return 1;
    }

    for (const auto& line : lines) {
        // your code here
    }

    return 0;
}
