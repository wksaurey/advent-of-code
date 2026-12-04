#include <cstddef>
#include <iostream>
#include <string>
#include <vector>
#include "util/io.h"

bool isTree(const std::vector<std::string>& forest_map,
            int row_index, int col_index) {
    std::size_t height = forest_map.size();
    std::size_t width = forest_map[0].size();
    if (row_index >= 0 && row_index < height &&
        col_index >= 0 && col_index < width
    ){
        return forest_map[row_index][col_index] == '#';
    }
    return false;
}

std::size_t squareCount(const std::vector<std::string>& forest_map,
                        int row_index, int col_index) {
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

std::size_t rotatedSquareCount(const std::vector<std::string>& forest_map,
                        int row_index, int col_index) {
    std::size_t square_count = 0;
    std::size_t height = forest_map.size();
    std::size_t width = forest_map[0].size();
    for (int y_offset = 0;
        row_index+y_offset < height && col_index+y_offset < width;
        y_offset++
    ) {
        for (int x_offset = 1;
            row_index+x_offset < height && col_index+x_offset < width;
            x_offset++
        ) {
            std::cout << "Top Left: Row " << row_index << ", Col " << col_index << '\n';
            std::cout << "Top Right: Row " << row_index+y_offset << ", Col " << col_index+x_offset  << '\n';
            std::cout << "Bottom Left: Row " << row_index+x_offset << ", Col " << col_index-y_offset  << '\n';
            std::cout << "Bottom Right: Row " << row_index+x_offset+y_offset << ", Col " << col_index+x_offset  << "\n\n";
            std::cout << "top_right" << isTree(forest_map, row_index+y_offset, col_index+x_offset);
            std::cout << "bottom_left" << isTree(forest_map, row_index+x_offset, col_index-y_offset);
            std::cout << "bottom_right" << isTree(forest_map, row_index+x_offset+y_offset, col_index+x_offset);
            bool top_right = isTree(forest_map, row_index+y_offset, col_index+x_offset);
            bool bottom_left = isTree(forest_map, row_index+x_offset, col_index-y_offset);
            bool bottom_right = isTree(forest_map, row_index+x_offset+y_offset, col_index+x_offset);
            if (top_right && bottom_left && bottom_right) {
                std::cout << "Found Square: " << square_count << '\n';
                square_count++;
            }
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
    std::size_t part_one_square_count = 0;
    std::size_t part_two_square_count = 0;
    for (int row_index=0; row_index < height; row_index++) {
        for (int col_index=0; col_index < width; col_index++) {
            bool top_left = isTree(forest_map, row_index, col_index);
            if (!top_left) {
                continue;
            }
            std::cout << "Found top left: row " << row_index << ", col " << col_index << '\n';

            part_one_square_count += squareCount(forest_map, row_index, col_index);
            part_two_square_count += rotatedSquareCount(forest_map, row_index, col_index);
        }
    }
    std::cout << "Part 1 Square Count: " << part_one_square_count << '\n';
    std::cout << "Part 2 Square Count: " << part_two_square_count << '\n';

    return 0;
}
