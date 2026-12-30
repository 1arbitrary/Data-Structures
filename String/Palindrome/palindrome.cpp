#include <array>
#include <iterator>
#include <print>
#include <string>
#include <string_view>

 bool isPalindrome(std::string_view str) {
  if (str.empty() || str.length() == 1) {
    return true;
  }

  for (auto i{str.begin()}, j{str.end() - 1}; std::distance(i, j) > 0; i++, j--) {
    if ((*i) != (*j)) {
      return false;
    }
  }
  return true;
}

int main() {
  std::array<std::string, 8> test_cases{"madam", "racecar", "hello", "a",
                                        "",      "abba",    "abca",  "Aba"};

  for (auto elem : test_cases) {
    std::println("{} is palidrome : {}", elem, isPalindrome(elem));
  }
  return 0;
}