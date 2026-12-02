#include <cstddef>
#include <iostream>
#include <string>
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

    const std::string waypoints = "roygbv";

    for (const auto& instructions : lines) {
        std::cout << "Instructions: " << instructions << '\n';
        std::size_t robot_pos = 0;

        for (const auto& instruction : instructions) {
            char waypoint;
            do {
                robot_pos++;
                std::size_t waypoint_index = robot_pos % waypoints.length();
                waypoint = waypoints[waypoint_index];
            } while (waypoint != instruction);
        }
        std::cout << "Dist: " << robot_pos << '\n';
    }

    return 0;
}
