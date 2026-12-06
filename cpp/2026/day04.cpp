#include <cstddef>
#include <iostream>
#include <string>
#include <vector>
#include "util/io.h"

const std::string BUILD_CODE_FAILURE = "";

std::string buildCode(const std::string& barcode, std::string sequence) {
    // if barcode_char is ? then true
    // if sequence_char is ? then change sequence char to match barcode_char

    for (int index=0; index < barcode.size(); index++) {
        char barcode_char = barcode[index];
        char sequence_char = sequence[index % sequence.size()];
        if (barcode_char == '?') {
            continue;
        } else if (sequence_char == '?') {
            sequence = sequence.substr(0, index % sequence.size())
                                          + barcode_char
                                          + sequence.substr(index % sequence.size() + 1);
        } else if (barcode_char != sequence_char) {
            return BUILD_CODE_FAILURE;
        }
    }
    return sequence;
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

    std::size_t total_instruction_length_one = 0;
    std::size_t total_instruction_length_two = 0;
    for (const auto& line : lines) {
        std::cout << "---" << line << "---" << '\n';
        for (int index=0; index < line.size(); index++) {
            std::string pattern = line.substr(0, index+1);
            std::string build_code = buildCode(line, pattern);
            if (build_code != BUILD_CODE_FAILURE) {
                std::cout << pattern << " : " << build_code << '\n';
                total_instruction_length_one += build_code.size();
                break;
            }
        }
        std::cout << '\n';
    }
    std::cout << "Part One Total Length: " << total_instruction_length_one << '\n';
    std::cout << "Part Two Total Length: " << total_instruction_length_two << '\n';

    return 0;
}
