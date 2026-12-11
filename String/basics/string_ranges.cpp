#include <algorithm>
#include <array>
#include <functional>
#include <print>
#include <ranges>
#include <string>

struct Student {
  std::string name{};
  std::size_t age{};
};

int main() {
  std::string str{"programming"};
  /*
   * The idea here is that if the desired char exists in the range
   * provided then it won't be eq to str.end() and if it is eq to
   * str.end() that means the char doesn't exists in the given range.*/
  auto it = std::ranges::find(str, 'm');
  if (it != str.end()) {
    std::println("Found {} at {}", *it, it - str.begin());
  } else {
    std::println("Not Found !");
  }

  // searching from idx 4
  it = std::ranges::find(str.begin() + 4, str.end(), 'g');
  if (it != str.end()) {
    std::println("Found {} at {}", *it, it - str.begin());
  } else {
    std::println("Not Found");
  }

  // Pred Func
  auto IsVowel = [](char curr) {
    std::array<char, 5> vowels{'a', 'e', 'i', 'o', 'u'};
    for (auto elem : vowels) {
      if (curr == elem) {
        return true;
      }
    }
    return false;
  };

  it = std::ranges::find_if(str.begin(), str.end(), IsVowel);
  if (it != str.end()) {
    std::println("found : {} at {}", *it, it - str.begin());
  } else {
    std::println("Not Found ");
  }

  str = "dcabfe";
  std::println("Before Sorting : {}", str);
  std::ranges::sort(str);
  std::println("After Sorting : {}", str);

  // sorting in descending order now
  std::println("Before Descend Sorting : {}", str);
  std::ranges::sort(str, std::ranges::greater());
  std::println("Before Descend Sorting : {}", str);

  // sorting integers
  std::print("Before Sorting : ");
  std::array<int, 8> nums{45, 12, 89, 3, 21, 67, 8, 34};
  for (int elem : nums) {
    std::print("{}\t", elem);
  }
  std::println();

  std::ranges::sort(nums, std::ranges::less());
  std::print("Post Sort in Ascending : ");
  for (int elem : nums) {
    std::print("{}\t", elem);
  }
  std::println();

  std::array<int, 5> nums2{4, 2, 4, 1, 3};
  std::ranges::sort(nums2, std::ranges::less());
  std::print("Post Sort in Ascending : ");
  for (int elem : nums2) {
    std::print("{}\t", elem);
  }
  std::println();

  std::array<Student, 4> students{
      {{"Alice", 22}, {"Bob", 20}, {"Charlie", 22}, {"David", 20}}};

  std::ranges::sort(students, std::ranges::less(), &Student::age);
  std::print("Post Students Sort in Ascending : ");
  for (auto elem : students) {
    std::print("{} and {}\t", elem.name, elem.age);
  }
  std::println();

  std::ranges::stable_sort(students, std::ranges::less(), &Student::age);
  std::print("Post Students Stable_Sort in Ascending : ");
  for (auto elem : students) {
    std::print("{} and {}\t", elem.name, elem.age);
  }
  std::println();

  str = "abcdef";
  std::println("Before Reverse : {}", str);
  std::ranges::reverse(str);
  std::println("After Reverse : {}", str);

  str = "programming";
  auto res = std::views::filter(str, IsVowel);
  std::println("{}", res);
  str[2] = 'e';
  std::println("res : {}", res);

  auto mult_nums = std::views::transform(nums, [](int x) { return x * 2; });
  std::println("mult_nums : {}", mult_nums);
  nums.at(0) = 10;
  std::println("post update : {}",mult_nums);
  return 0;
}
