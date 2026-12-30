#include <array>
#include <cctype>
#include <print>
#include <string_view>

bool IsAnagram(std::string_view s1, std::string_view s2) {
  if (s1.length() != s2.length()) {
    return false;
  }

  std::array<unsigned int, 26> occ_s1{0};
  std::array<unsigned int, 26> occ_s2{0};

  for (unsigned int i{0}; i < s1.length(); i++) {
    auto rel_idx = static_cast<unsigned int>(s1.at(i) - 'a');
    occ_s1.at(rel_idx)++;

    rel_idx = static_cast<unsigned int>(s2.at(i) - 'a');
    occ_s2.at(rel_idx)++;
  }

  for (unsigned int i{0}; i < occ_s1.size(); i++) {
    if (occ_s1.at(i) != occ_s2.at(i)) {
      return false;
    }
  }

  return true;
}

int main() {
  std::string_view s1 = "zz";
  std::string_view s2 = "zy";

  std::println("{} and {} are anagrams : {}", s1, s2, IsAnagram(s1, s2));
  return 0;
}
