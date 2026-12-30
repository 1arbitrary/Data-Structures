#include <array>
#include <cstddef>
#include <print>
#include <string_view>

char first_repeating_char(std::string_view str) {
  if (str.length() < 1) {
    return '\0';
  }

  std::array<std::size_t, 26> occurrences{0};
  for (char ch : str) {
    auto rel_idx = static_cast<std::size_t>(ch - 'a');
    occurrences.at(rel_idx)++;
  }

  for (char ch : str) {
    auto rel_idx = static_cast<std::size_t>(ch - 'a');
    if (occurrences.at(rel_idx) == 1) {
      return ch;
    }
  }
  return '\0';
}

int main() {
  constexpr std::array<std::string_view, 12> testCases{
      "swiss", "aabbcc", "leetcode", "loveleetcode", "aabbcd", "abcdef",
      "a",     "aa",     "",         "abcabcde",     "zzxxy",  "aabccdeff"};

  for (auto test : testCases) {
    std::println("Returned char : {}", first_repeating_char(test));
  }
  return 0;
}
