#include "str_util.h"
#include <sstream>
#include <string>
#include <vector>

void splitString(std::string& input, char delimiter, std::string arr[], int& index) {
    std::istringstream stream(input);

    std::string token;

    while (std::getline(stream, token, delimiter)) {
        arr[index++] = token;
    }
}

std::vector<std::string> splitLine(const std::string& line) {
    std::vector<std::string> result;
    std::istringstream string_stream(line);

    std::string element;

    while (string_stream >> element) {
        result.push_back(element);
    }

    return result;
}
