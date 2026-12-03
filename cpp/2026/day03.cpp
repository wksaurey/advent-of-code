#include <cstddef>
#include <iostream>
#include <string>
#include <vector>
#include "util/io.h"

bool isTree(const std::vector<std::string>& forest_map,
            std::size_t row_index, std::size_t col_index) {
    return forest_map[row_index][col_index] == '#';
}

std::size_t squareCount(const std::vector<std::string>& forest_map,
                        std::size_t row_index, std::size_t col_index) {
    std::size_t square_count = 0;
    std::size_t height = forest_map.size();
    std::size_t width = forest_map[0].size();
    for (std::size_t offset = 1;
        row_index+offset < height && col_index+offset < width;
        offset++
    ) {
        bool top_right = isTree(forest_map, row_index, col_index+offset);
        bool bottom_left = isTree(forest_map, row_index+offset, col_index);
        bool bottom_right = isTree(forest_map, row_index+offset, col_index+offset);
        if (top_right && bottom_left && bottom_right) {
            square_count++;
        }
    }
    return square_count;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cerr << "Missing input arg\n";
        return 1;
    }
    std::string filename = argv[1];
    auto forest_map = readLines(filename);

    if (forest_map.empty()) {
        std::cerr << "Error opening the file or file is empty!\n";
        return 1;
    }

    // find tree
    // look down and to the right diagonally until edge of forest map
    // for each tree found find other two corners using the row/col index of the other trees

    std::size_t height = forest_map.size();
    std::size_t width = forest_map[0].size();
    std::size_t square_count = 0;
    for (std::size_t row_index=0; row_index < height; row_index++) {
        for (std::size_t col_index=0; col_index < width; col_index++) {
            bool top_left = isTree(forest_map, row_index, col_index);
            if (!top_left) {
                continue;
            }

            square_count += squareCount(forest_map, row_index, col_index);
        }
    }
    std::cout << "Square Count: " << square_count << '\n';

    return 0;
}
