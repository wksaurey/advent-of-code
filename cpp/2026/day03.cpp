#include <cstddef>
#include <iostream>
#include <string>
#include <vector>
#include "util/io.h"

const char BAD_VALUE = 'x';

struct Point {
    int row;
    int col;
};

class ForestMap {
    std::vector<std::string> forest_map_;
    int height_;
    int width_;

public:
    explicit ForestMap(const std::vector<std::string>& forest_map)
        : forest_map_(forest_map),
          height_(static_cast<int>(forest_map_.size())),
          width_(static_cast<int>(forest_map_[0].size()))
    {
    }

    int getHeight() const {
        return height_;
    }

    int getWidth() const {
        return width_;
    }

    char getValue(const Point& point) const {
        const int row_index = point.row;
        const int col_index = point.col;
        if (row_index >= 0 && row_index < height_ &&
            col_index >= 0 && col_index < width_
        ){
            return forest_map_[static_cast<std::size_t>(row_index)]
                              [static_cast<std::size_t>(col_index)];
        }
        return BAD_VALUE;
    }

    bool isTree(const Point& point) const {
        char value = getValue(point);
        return value == '#';
    }
};

int countSquares(const ForestMap& forest_map, const Point top_left_point) {
    const int row_index = top_left_point.row;
    const int col_index = top_left_point.col;
    int square_count = 0;
    for (int offset = 1;
        row_index+offset < forest_map.getHeight() && col_index+offset < forest_map.getWidth();
        offset++
    ) {
        const Point top_right_point{row_index, col_index+offset};
        const Point bottom_left_point{row_index+offset, col_index};
        const Point bottom_right_point{row_index+offset, col_index+offset};
        bool top_right = forest_map.isTree(top_right_point);
        bool bottom_left = forest_map.isTree(bottom_left_point);
        bool bottom_right = forest_map.isTree(bottom_right_point);
        if (top_right && bottom_left && bottom_right) {
            square_count++;
        }
    }
    return square_count;
}

int countRotatedSquares(const ForestMap& forest_map, const Point top_left_point) {
    const int row_index = top_left_point.row;
    const int col_index = top_left_point.col;
    int square_count = 0;
    for (int y_offset = 0;
        row_index+y_offset < forest_map.getHeight();
        y_offset++
    ) {
        for (int x_offset = 1;
            col_index+x_offset < forest_map.getWidth();
            x_offset++
        ) {
            const Point top_right_point{
                row_index+y_offset, col_index+x_offset};
            const Point bottom_left_point{
                row_index+x_offset, col_index-y_offset};
            const Point bottom_right_point{
                row_index+x_offset+y_offset, col_index+x_offset-y_offset};

#ifdef DEBUG
            std::cout << "Top Left: Row " << top_left_point.row
                      << ", Col " << top_left_point.col << " = "
                      << forest_map.getValue(top_left_point) << '\n';
            std::cout << "Top Right: Row " << top_right_point.row
                      << ", Col " << top_right_point.col << " = "
                      << forest_map.getValue(top_right_point) << '\n';
            std::cout << "Bottom Left: Row " << bottom_left_point.row
                      << ", Col " << bottom_left_point.col << " = "
                      << forest_map.getValue(bottom_left_point) << '\n';
            std::cout << "Bottom Right: Row " << bottom_right_point.row
                      << ", Col " << bottom_right_point.col << " = "
                      << forest_map.getValue(bottom_right_point) << "\n\n";
#endif

            bool top_right = forest_map.isTree(top_right_point);
            bool bottom_left = forest_map.isTree(bottom_left_point);
            bool bottom_right = forest_map.isTree(bottom_right_point);
            if (top_right && bottom_left && bottom_right) {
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

    auto lines = readLines(filename);

    if (lines.empty()) {
        std::cerr << "Error opening the file or file is empty!\n";
        return 1;
    }

    ForestMap forest_map(lines);

    // find tree
    // look down and to the right diagonally until edge of forest map
    // for each tree found find other two corners using the row/col index of the other trees

    int part_one_square_count = 0;
    int part_two_square_count = 0;
    for (int row_index=0; row_index < forest_map.getHeight(); row_index++) {
        for (int col_index=0; col_index < forest_map.getWidth(); col_index++) {
            const Point top_left_point = Point{row_index, col_index};
            bool top_left = forest_map.isTree(top_left_point);
            if (!top_left) {
                continue;
            }
            part_one_square_count += countSquares(forest_map, top_left_point);
            part_two_square_count += countRotatedSquares(forest_map, top_left_point);
        }
    }
    std::cout << "Part 1 Square Count: " << part_one_square_count << '\n';
    std::cout << "Part 2 Square Count: " << part_two_square_count << '\n';

    return 0;
}
