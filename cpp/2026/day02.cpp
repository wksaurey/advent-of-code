#include <cstddef>
#include <iostream>
#include <map>
#include <string>
#include "util/io.h"

std::size_t getDist(const std::string& instructions) {
    const std::string waypoints = "roygbv";
    std::size_t robot_pos = 0;
    for (const auto& instruction : instructions) {
        char waypoint;
        do {
            robot_pos++;
            std::size_t waypoint_index = robot_pos % waypoints.length();
            waypoint = waypoints[waypoint_index];
        } while (waypoint != instruction);
    }
    return robot_pos;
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

    // put instructions in map to pull from
    // start with r (if possible)
    // move through the string in reverse order 
    // if instruction all used up, skip to the next furthest

    const std::string rev_waypoints = "rvbgyo";

    for (const auto& instructions : lines) {
        std::cout << "Instructions: " << instructions << '\n';

        std::map<char, std::size_t> waypoint_counts;
        for (const auto& instruction : instructions) {
            waypoint_counts[instruction]++;
        }

        std::string optimized_instructions;
        std::size_t rev_steps = 0;
        while (!waypoint_counts.empty()) {
            std::size_t rev_waypoint_index = rev_steps % rev_waypoints.length();
            char waypoint = rev_waypoints[rev_waypoint_index];
            auto waypoint_count = waypoint_counts.find(waypoint);

            if (waypoint_count != waypoint_counts.end()) {
                waypoint_count->second--;

                if (waypoint_count->second == 0) {
                    waypoint_counts.erase(waypoint_count);
                }

                optimized_instructions.push_back(waypoint);
            } else {
                rev_steps++;
            }
        }

        std::size_t robot_pos_part_one = getDist(instructions);
        std::cout << "Part One Dist: " << robot_pos_part_one << '\n';
        std::size_t robot_pos_part_two = getDist(optimized_instructions);
        std::cout << "Optimized Instructions: " << optimized_instructions << '\n';
        std::cout << "Part Two Dist: " << robot_pos_part_two << '\n';
    }

    return 0;
}
