#include <array>
#include <iterator>
#include <print>
#include <string>
#include <utility>

std::string reverseString(std::string& str) {
  if (str.length() > 1) {
    for (auto i{str.begin()}, j{str.end() - 1}; std::distance(i, j) > 0; i++, j--) {
      std::swap(*i, *j);
    }
  } else if (str.empty()) {
    std::println("Empty String !");
  }
  return str;
}

int main() {
  std::array<std::string, 5> cases{"abcde", "abcd", "a", "", "aa"};
  for (std::string elem : cases) {
    std::println("Pre Reversal : {}", elem);
    std::println("Post Reversal : {}", reverseString(elem));
  }
  return 0;
}