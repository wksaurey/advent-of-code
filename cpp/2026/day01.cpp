#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>
#include "util/io.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cerr << "Missing input arg" << "\n";
        return 1;
    }
    std::string filename = argv[1];
    auto lines = readLines(filename);

    if (lines.empty()) {
        std::cerr << "Error opening the file or file is empty!" << "\n";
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
                return a.second > b.second;
              });
    for (const auto& value_pair : value_pairs) {
         std::cout << value_pair.first << ": " << value_pair.second << "\n";
    }
    std::cout << "Result: " << value_pairs[0].first * value_pairs[1].first * value_pairs[2].first << "\n";

    return 0;
}
