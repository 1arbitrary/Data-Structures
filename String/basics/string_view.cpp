#include <print>
#include <string_view>
int main() {
  std::string text{"Hello"};
  std::string_view str{text};

  text[0] = 'J';
  std::println("{}", text);
  std::println("{}", str);

  std::println("Capacity of the string text : {}", text.capacity());
  // text += "a much longer string";
  text += "a";
  std::println("output of text post append : {}", text);
  std::println("capacity of text post append : {}", text.capacity());
  std::println("Output of str post append : {}", str);

  str.remove_prefix(1);
  std::println("post prefix removal : {} and size: {}", str, str.size());
  std::println("str.data() : {}", static_cast<const void *>(str.data()));
  str.remove_suffix(1);
  std::println("post suffix removal : {} and size: {}", str, str.size());
  std::println("str.data() : {}", static_cast<const void *>(str.data()));
  return 0;
}
