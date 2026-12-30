#include <array>
#include <print>
#include <string>

int main() {
  std::string str1{"Hello"};
  while (str1.size() < 40) {
    std::println("Pre-Append : {}", static_cast<const void *>(str1.data()));
    str1 += 'x';
    std::println("Post-Append : {}", static_cast<const void *>(str1.data()));
    std::println("Size of str 1 : {}", str1.size());
    std::println("Capacity of str 1 : {}\n", str1.capacity());
  }
  return 0;
}
