#include <array>
#include <cctype>
#include <cmath>
#include <print>
#include <string>
#include <string_view>

bool validateString(std::string_view str) {
  if (str.length() > 0) {
    for (char ch : str) {
      if (!std::isalpha(ch)) {
        return false;
      }
    }
  } else {
    return false;
  }
  return true;
}

int main() {
  std::string str{"programming"};
  std::array<std::size_t, 26> occurrences{0};
  std::size_t first_elem = static_cast<std::size_t>('a');

  for (char elem : str) {
    occurrences.at(static_cast<std::size_t>(elem) - first_elem)++;
  }

  std::size_t i{97};
  for (auto elem : occurrences) {
    if (elem > 0) {
      std::println("{} : {}", static_cast<char>(i), elem);
    }
    i++;
  }

  str = "HeLLo WoRLd! 123 programming";
  const std::string vowels = "aeiou";
  std::size_t vowels_count{0}, consonants{0}, non_alpha{0};

  for (char ch : str) {
    if (std::isalpha(ch)) {
      if (vowels.contains(static_cast<char>(std::tolower(ch)))) {
        vowels_count++;
        continue;
      }
      consonants++;
    } else {
      non_alpha++;
    }
  }
  std::println("vowels {} : consonants {} : non_alpha : {}", vowels_count, consonants, non_alpha);
  std::array<std::string, 7> test_cases{"Hello!",     "ABCDEF",      "",   "12345",
                                        "HelloWorld", "Hello_World", "   "};

  std::println("Test Cases : ");
  for (std::string elem : test_cases) {
    if (validateString(elem)) {
      std::println("SUCCESS");
    } else {
      std::println("FAILURE");
    }
  }
  return 0;
}
