#include <array>
#include <cstddef>
#include <print>
#include <string>
#include <string_view>

struct PrefixTest {
  std::string_view s1;
  std::string_view s2;
  std::string_view s3;
};

std::string LongestCommonPrefix(PrefixTest pf) {
  if (pf.s1.empty() || pf.s2.empty() || pf.s3.empty()) {
    return "";
  }

  std::string longest_str{};
  std::size_t j{0};

  while (j < pf.s1.length() && j < pf.s2.length() && j < pf.s3.length()) {
    if ((pf.s1.at(j) == pf.s2.at(j)) && pf.s1.at(j) == pf.s3.at(j)) {
      longest_str += pf.s1.at(j);
    } else {
      break;
    }
    j++;
  }
  return longest_str;
}

int main() {
  constexpr std::array<PrefixTest, 10> tests{
      {{.s1 = "flower", .s2 = "flow", .s3 = "flight"},
       {.s1 = "dog", .s2 = "racecar", .s3 = "car"},
       {.s1 = "interspecies", .s2 = "interstellar", .s3 = "interstate"},
       {.s1 = "apple", .s2 = "app", .s3 = "application"},
       {.s1 = "a", .s2 = "a", .s3 = "a"},
       {.s1 = "abc", .s2 = "abcd", .s3 = "abcde"},
       {.s1 = "abc", .s2 = "ab", .s3 = "a"},
       {.s1 = "", .s2 = "abc", .s3 = "abcd"},
       {.s1 = "same", .s2 = "same", .s3 = "same"},
       {.s1 = "prefix", .s2 = "preform", .s3 = "prevent"}}};

  for (auto test : tests) {
    std::println("longest str : {}", LongestCommonPrefix(test));
  }

  return 0;
}
