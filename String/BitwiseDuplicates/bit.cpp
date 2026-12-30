#include <cstdint>
#include <print>
#include <string>
#include <string_view>

struct Operate {
  std::uint32_t x;
  std::uint32_t k;
};

std::uint32_t setBit(Operate oper) {
  unsigned int mask = 1u << oper.k;
  return (oper.x | mask);
}

bool isSet(Operate oper) {
  std::size_t mask = 1u << oper.k;
  return (oper.x & mask) != 0;
}

int main() {
  std::uint32_t occurrences{0};
  std::string_view str{"Programming"};

  for (char ch : str) {
    std::uint32_t rel_idx = static_cast<std::uint32_t>(static_cast<char>(std::tolower(ch)) - 'a');
    if (isSet({occurrences, rel_idx})) {
      std::println("{}", ch);
    } else {
      occurrences = setBit({occurrences, rel_idx});
    }
  }

  std::println("Post checks : {}\n", occurrences);
  return 0;
}
