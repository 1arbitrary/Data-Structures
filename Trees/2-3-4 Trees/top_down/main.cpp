#include "twothreefour.hpp"
#include <array>
#include <print>

int main()
{
  TwoThreeFour<int> t;
  std::array<int, 19> insert_vals { 40, 20, 60, 10, 30, 50, 70, 5, 15, 25, 35, 45, 55, 65, 75, 1, 7, 13, 17 };
  std::array<int, 19> delete_vals { 75, 65, 55, 45, 35, 25, 15, 5, 70, 60, 50, 40, 30, 20, 10, 17, 13, 7, 1 };

  for (int x : insert_vals) {
    t.insert(x);
  }
  t.print();

  for (int value : delete_vals) {
    std::println("Deleting Value : {}", value);
    t.Delete(value); 
    t.print();
  }
  return 0;
}
