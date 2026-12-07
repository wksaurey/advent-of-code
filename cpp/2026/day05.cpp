#include <iostream>
#include <string>
#include <vector>
#include <regex>
#include "util/io.h"
#include "util/str_util.h"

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

    std::vector<std::string> instructions = splitLine(lines[0]);

    for (const auto& instruction : instructions) {
        std::cout << instruction << '\n';

        //[*A]
        if (instruction.find(R"(*)") != std::string::npos) {
            int a;
            std::smatch matches;
            std::regex pattern(R"(.*(\d)+]$)");
            if (std::regex_match(instruction, matches, pattern)) {
                a = std::stoi(matches[1]);   
            }
            std::cout << "multiply by " << a << '\n';
        }

        //[/A]
        else if (instruction.find(R"(/)") != std::string::npos) {
            int a;
            std::smatch matches;
            std::regex pattern(R"(.*(\d)+]$)");
            if (std::regex_match(instruction, matches, pattern)) {
                a = std::stoi(matches[1]);   
            }
            std::cout << "divide by " << a << '\n';
        }

        //[A->B]
        else if (instruction.find(R"(->)") != std::string::npos) {
            int a;
            int b;
            std::smatch matches;
            std::regex pattern(R"(^\[(\d)+.*(\d)+]$)");
            if (std::regex_match(instruction, matches, pattern)) {
                a = std::stoi(matches[1]);
                b = std::stoi(matches[2]);
            }
            std::cout << "change " << a << " to " << b << '\n';
        }

        //[oct]
        else if (instruction.find(R"(oct)") != std::string::npos) {
            std::cout << "change to oct" << '\n';
        }

        //[bksp]
        else if (instruction.find(R"(bksp)") != std::string::npos) {
            std::cout << "backspace" << '\n';
        }

        //[A]
        else {
            int a;
            std::smatch matches;
            std::regex pattern(R"(^\[(\d)]$)");
            if (std::regex_match(instruction, matches, pattern)) {
                a = std::stoi(matches[1]);
            }
            std::cout << "append " << a << '\n';
        }
    }

    return 0;
}
