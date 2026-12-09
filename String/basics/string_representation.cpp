#include <cstring>
#include <print>
#include <string>

int main() {
  std::string str1{"Hello"};
  char str2[] = "Hello";

  std::println("Size of str1 obj using sizeof : {}", sizeof(str1));
  std::println("Size of char str2[] using sizeof : {}",
               sizeof(str2) / sizeof(str2[0]));

  std::println("Size of std::string str : {}\n", str1.size());
  std::println("Length of std::string str1.length : {}", str1.length());
  std::println("Length of str2[] using strlen : {}\n", std::strlen(str2));
  std::println("Capacity of std::string str1.capacity : {}", str1.capacity());
  return 0;
}
