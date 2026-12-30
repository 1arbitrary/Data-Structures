#include <array>
#include <cstddef>
#include <cstdint>
#include <print>
#include <string_view>

bool isSet(std::uint32_t x, auto k) {
  std::uint32_t mask = 1u << k;
  return (x & mask) != 0;
}

std::uint32_t setBit(std::uint32_t x, auto k) {
  std::uint32_t mask = 1u << k;
  return x | mask;
}

std::uint32_t clearBit(std::uint32_t x, auto k) {
  std::uint32_t mask = 1u << k;
  return x & ~mask;
}

std::size_t LongestSubstr(std::string_view str) {
  if (str.empty()) {
    return 0;
  } else if (str.length() == 1) {
    return 1;
  }

  std::uint32_t bit{0};
  std::size_t window_size{0};
  std::size_t i{0}, j{0}, max_window_size{0};
  while (j < str.length()) {
    if (isSet(bit, static_cast<std::size_t>(str.at(j) - 'a'))) {
      if (window_size == 1) {
        i++, j++;
        continue;
      }
      for (; i < j; i++) {
        if (str.at(i) == str.at(j)) {
          bit = clearBit(bit, static_cast<std::size_t>(str.at(i) - 'a'));
          bit = setBit(bit, static_cast<std::size_t>(str.at(j) - 'a'));
          i++, j++;
          break;
        }
        bit = clearBit(bit, static_cast<std::size_t>(str.at(i) - 'a'));
        window_size--;
      }
    } else {
      bit = setBit(bit, static_cast<std::size_t>(str.at(j) - 'a'));
      j++, window_size++;
      if (window_size > max_window_size) {
        max_window_size = window_size;
      }
    }
  }

  return max_window_size;
}

int main() {
  constexpr std::array<std::string_view, 12> tests{"abcabcbb", "bbbbb",   "pwwkew", "abcdef",
                                                   "",         "a",       "aa",     "abba",
                                                   "dvdf",     "tmmzuxt", "anviaj", "abcadef"};

  for (auto elem : tests) {
    std::println("longest substr for {} : {}", elem, LongestSubstr(elem));
  }

  return 0;
}
