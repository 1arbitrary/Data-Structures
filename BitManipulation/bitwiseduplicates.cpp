#include <print>

struct Operate {
  unsigned int x;
  unsigned int k;
};

extern unsigned int toggleBit(Operate oper) {
  unsigned int mask = 1u << oper.k;
  return oper.x ^ mask;
}

extern unsigned int clearBit(Operate oper) {
  unsigned int mask = 1u << oper.k;
  return oper.x & ~mask;
}

extern unsigned int setBit(Operate oper) {
  unsigned int mask = 1u << oper.k;
  return oper.x | mask;
}

extern bool isSet(Operate oper) {
  unsigned int mask = 1u << oper.k;
  return (oper.x & mask) != 0;
}

int main() {
  Operate oper{.x = 13, .k = 2};
  //   std::println("{}", isSet(oper));
  //   std::println("Prior : {} and Post : {}", oper.x, setBit(oper));
  std::println("Prior : {} and Post : {}", oper.x, toggleBit(oper));
  return 0;
}