// Basic std::string operations:
// append, concatenation, insertion, erasure,
// searching, substring extraction and comparison.

#include <print>
#include <string>

int main() {
  std::string first{"Hello"};
  std::string second{"world"};

  // APPENDS THE STRING second to STRING first
  first.append(second);
  std::println("{}", first);

  // APPENDS THE CHAR TO THE STRING
  // first += "!";
  // std::println("{}", first);

  // APPENDS THE STRING second TO STRING first, temporary ;;
  std::println("{}", first + second);

  first.insert(1, "XYZ");
  std::println("{}", first);

  first.erase(0, 2);
  std::println("{}", first);

  // RETURNS THE FIRST OCCURRENCE
  std::println("{}", first.find('l'));
  // USE rfind() for finding last occurrence

  std::println("{}", first.substr(2, 3));
  std::println("compare : {}", first.compare("ball"));
  return 0;
}
