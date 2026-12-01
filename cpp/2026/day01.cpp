#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "util/io.h"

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

    std::map<int, int> value_counts;
    for (const auto& line : lines) {
        int value = std::stoi(line);
        value_counts[value]++;
    }

    std::vector<std::pair<int, int>> value_pairs(
        value_counts.begin(), value_counts.end());
    std::sort(value_pairs.begin(), value_pairs.end(),
              [](const auto& a, const auto& b) {
                  return a.second > b.second; // part1 descending order
              });

    auto multiply_first_three = [](const std::vector<std::pair<int, int>>& result_pairs) {
        return result_pairs[0].first * result_pairs[1].first * result_pairs[2].first;
    };

    const int part_one_result = multiply_first_three(value_pairs);
    std::cout << "Part 1 Result: " << part_one_result << "\n";

    std::sort(value_pairs.begin(), value_pairs.end(),
              [](const auto& a, const auto& b) {
                  return a.second < b.second; // part2 ascending order
              });
    const int part_two_result = multiply_first_three(value_pairs);
    std::cout << "Part 2 Result: " << part_two_result << "\n";

    return 0;
}
