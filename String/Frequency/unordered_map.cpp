#include <print>
#include <string>
#include <unordered_map>
#include <utility>

int main() {
  std::string __str{"programming"};
  std::unordered_map<char, std::size_t> __unordered;

  for (char ch : __str) {
    auto __target_itr = __unordered.find(ch);
    if (__target_itr == __unordered.end()) {
      __unordered.insert(std::pair<char, std::size_t>(ch, 1));
    } else {
      __target_itr->second++;
    }
  }

  for (auto elem : __unordered) {
    if (elem.second > 1) {
      std::println("{} : {}", elem.first, elem.second);
    }
  }
  return 0;
}
