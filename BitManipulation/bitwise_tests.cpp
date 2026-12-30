#include <gtest/gtest.h>

struct Operate {
  unsigned int x;
  unsigned int k;
};

unsigned int toggleBit(Operate oper) {
  unsigned int mask = 1u << oper.k;
  return oper.x ^ mask;
}

unsigned int clearBit(Operate oper) {
  unsigned int mask = 1u << oper.k;
  return oper.x & ~mask;
}

unsigned int setBit(Operate oper) {
  unsigned int mask = 1u << oper.k;
  return oper.x | mask;
}

bool isSet(Operate oper) {
  unsigned int mask = 1u << oper.k;
  return (oper.x & mask) != 0;
}
// isSet tests
TEST(BitWiseTests, DetectsSetBit) { EXPECT_TRUE(isSet({13, 2})); }

TEST(BitWiseTests, DetectsUnsetBit) { EXPECT_FALSE(isSet({10, 0})); }

// setBit tests
TEST(BitWiseTests, SetsUnsetBit) { EXPECT_EQ(setBit({9, 2}), 13u); }

TEST(BitWiseTests, SettingAlreadySetBitChangesNothing) { EXPECT_EQ(setBit({10, 3}), 10u); }

// clearBit tests
TEST(BitWiseTests, ClearsSetBit) { EXPECT_EQ(clearBit({13, 2}), 9u); }

TEST(BitWiseTests, ClearingAlreadyUnsetBitChangesNothing) { EXPECT_EQ(clearBit({8, 2}), 8u); }

// toggleBit tests
TEST(BitWiseTests, TogglesSetBitOff) { EXPECT_EQ(toggleBit({13, 2}), 9u); }

TEST(BitWiseTests, TogglesUnsetBitOn) { EXPECT_EQ(toggleBit({9, 2}), 13u); }

TEST(BitWiseTests, TogglingTwiceRestoresOriginalValue) {
  unsigned int original = 13;
  unsigned int once = toggleBit({original, 2});
  unsigned int twice = toggleBit({once, 2});

  EXPECT_EQ(twice, original);
}
