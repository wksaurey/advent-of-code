#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>

std::string readToLine(const std::string& filename) {
    std::string line;
    std::ifstream file(filename);

    if (file.is_open()) {
        std::string temp_line;
        while (std::getline(file, temp_line)) {
            line = line + temp_line;
        }
        file.close();
    }

    return line;
}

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
    std::string line = readToLine(filename);

    if (line.empty()) {
        std::cerr << "Error opening the file or file is empty!\n";
        return 1;
    }

    std::cout << "---" << line << "---" << '\n';
    for (int index=0; index < line.size(); index++) {
        std::string pattern = line.substr(0, index+1);
        std::string build_code = buildCode(line, pattern);
        if (build_code != BUILD_CODE_FAILURE) {
            std::cout << pattern << " : " << build_code << '\n';
            std::cout << "Length: " << build_code.size() << '\n';
            break;
        }
    }
    std::cout << '\n';

    return 0;
}
