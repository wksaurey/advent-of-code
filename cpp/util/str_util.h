#ifndef UTIL_STR_UTIL_H
#define UTIL_STR_UTIL_H

#include <string>
#include <vector>

void splitString(std::string& input, char delimiter, std::string arr[], int& index);
std::vector<std::string> splitLine(const std::string& line);

#endif // UTIL_STR_UTIL_H
