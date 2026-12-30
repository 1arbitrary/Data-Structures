#include <array>
#include <cstddef>
#include <print>
#include <string_view>

struct Sequence {
  std::string_view s;
  std::string_view t;
};

bool IsSubsequence(Sequence seq) {
  if (seq.s.empty()) {
    return true;
  }

  std::size_t i{0}, j{0};
  while (i < seq.s.length() && j < seq.t.length()) {
    if (seq.s.at(i) == seq.t.at(j)) {
      i++, j++;
    } else {
      j++;
    }
  }

  return i == seq.s.length();
}

int main() {
  constexpr std::array<Sequence, 14> tests{{{.s = "ace", .t = "abcde"},
                                            {.s = "aec", .t = "abcde"},
                                            {.s = "abc", .t = "ahbgdc"},
                                            {.s = "axc", .t = "ahbgdc"},
                                            {.s = "", .t = "abc"},
                                            {.s = "abc", .t = ""},
                                            {.s = "", .t = ""},
                                            {.s = "abc", .t = "abc"},
                                            {.s = "aaaa", .t = "aaaaaaaa"},
                                            {.s = "aaa", .t = "aa"},
                                            {.s = "ab", .t = "ba"},
                                            {.s = "acb", .t = "ahbgdc"},
                                            {.s = "abcdef", .t = "abcdefg"},
                                            {.s = "abcdefg", .t = "abcdef"}}};

  for (auto test_case : tests) {
    std::println("{} is a subsequence of {} : {}", test_case.s, test_case.t,
                 IsSubsequence(test_case));
  }
  return 0;
}
