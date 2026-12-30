#include <array>
#include <cstddef>
#include <print>
#include <string>
#include <string_view>

std::string CompressString(std::string_view str) {
  if (str.empty()) {
    return "";
  }

  std::string accumulated_string{};
  std::size_t i{0}, occurrences{0};
  while (i < str.length()) {
    char ch = str.at(i);
    while (i < str.length() && str.at(i) == ch) {
      i++, occurrences++;
    }
    accumulated_string += ch;
    if (occurrences > 1) {
      accumulated_string += std::to_string(occurrences);
    }
    occurrences = 0;
  }

  return accumulated_string;
}

int main() {
  constexpr std::array<std::string_view, 12> tests{
      "aaabbc",     "abc",          "aabbbaa",  "aaaaa",  "a",         "",
      "aaabccccdd", "aabbccddeeff", "zzzzzzzz", "ababab", "111222333", "aabbaa"};

  for (auto test : tests) {
    std::println("Compressed String : {}", CompressString(test));
  }
  return 0;
}
