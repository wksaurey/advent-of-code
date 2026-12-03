#include <string>
#include <cstddef>
int a(const std::string& s, int n) { auto i = n % std::ssize(s); return s[i]; }
int b(const std::string& s, std::size_t n) { std::size_t i = n % s.size(); return s[i]; }
