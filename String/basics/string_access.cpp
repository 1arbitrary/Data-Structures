#include <print>
#include <string>

int main()
{
  std::string str1{"Hello"};

  std::println("using operator [] : {}", str1[1]);
  std::println("using at() : {}", str1.at(4));

  // READ OPERATIONS
  std::println("front() {}", str1.front());
  std::println("back() {}", str1.back());

  // WRITE OPERATIONS
  char &ch = str1.front();
  ch = 'x';
  std::println("post front update: {}", str1);

  char &en = str1.back();
  en = 's';
  std::println("post rear update: {}", str1);

  // EMPTY STRING CHECK
  // str1.clear();
  // throws an assertion failure
  // std::println("Empty Access Check : {}", str1.front());

  // use begin and end for modifying the returned iterators
  // for (auto itr = str1.begin(); itr != str1.end(); itr++) {
  //   std::println("char : {}", *itr);
  // }

  // FOR READ ONLY OPERATIONS USE cbegin() and cend() "const methods"
  for (std::string::const_iterator itr = str1.cbegin(); itr != str1.cend(); itr++)
  {
    std::println("char : {}", *itr);
  }
  std::println();

  // for (std::reverse_iterator<std::string::iterator> itr{str1.rbegin()}; itr != str1.rend(); itr++)
  // {
  //   std::println("reverse val : {}", *itr);
  // }

  // FOR READ ONLY OPERATIONS USE crbegin() and crend() "const methods"
  for (std::reverse_iterator<std::string::const_iterator> itr{str1.crbegin()}; itr != str1.crend(); itr++)
  {
    std::println("reverse const itr val : {}", *itr);
  }
  return 0;
}
