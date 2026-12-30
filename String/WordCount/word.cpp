#include <array>
#include <cctype>
#include <cstddef>
#include <print>
#include <string>
#include <string_view>

std::size_t countWords(std::string_view str) {
  if (str.empty()) {
    return 0;
  }

  std::size_t word_count{0};
  for (std::size_t i{0}; i < str.length(); i++) {
    if (!std::isspace(static_cast<int>(str.at(i)))) {
      word_count++;
      for (; i < str.length(); i++) {
        if (std::isspace(static_cast<int>(str.at(i)))) {
          break;
        }
      }
    }
  }
  return word_count;
}

int main() {
  std::array<std::string, 10> test_cases{
      "Hello World",         "  Hello   World  ",  "",    "     ", "Hello", "Hello, World!",
      "Hello\tWorld\nAgain", "C++ is interesting", "123", "!!!"};

  for (std::string _case : test_cases) {
    std::println("String {} has {} words.", _case, countWords(_case));
  }

  return 0;
}
