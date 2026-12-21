// Copyright 2026 Roman Malakhov

#include <gtest/gtest.h>

#include <stdexcept>

#include "../lib_dsu/lib_dsu.h"

TEST(DSUTest, ElementsInitiallyBelongToSeparateSets) {
  DSU dsu(4);

  for (size_t i = 1; i <= 4; ++i) {
    EXPECT_EQ(dsu.find(i), i - 1);
  }
}

TEST(DSUTest, FindThrowsOnInvalidElementNumber) {
  DSU dsu(4);

  EXPECT_THROW(dsu.find(0), std::out_of_range);
  EXPECT_THROW(dsu.find(5), std::out_of_range);
}

TEST(DSUTest, JoinThrowsOnInvalidElementNumber) {
  DSU dsu(4);

  EXPECT_THROW(dsu.join(0, 1), std::out_of_range);
  EXPECT_THROW(dsu.join(1, 0), std::out_of_range);
  EXPECT_THROW(dsu.join(1, 5), std::out_of_range);
  EXPECT_THROW(dsu.join(5, 1), std::out_of_range);
}

TEST(DSUTest, JoinConnectsTwoElements) {
  DSU dsu(3);

  EXPECT_NE(dsu.find(1), dsu.find(2));

  EXPECT_NO_THROW(dsu.join(1, 2));

  EXPECT_EQ(dsu.find(1), dsu.find(2));
}

TEST(DSUTest, JoinConnectsSeveralElements) {
  DSU dsu(5);

  dsu.join(1, 2);
  dsu.join(2, 3);
  dsu.join(4, 5);

  EXPECT_EQ(dsu.find(1), dsu.find(2));
  EXPECT_EQ(dsu.find(2), dsu.find(3));
  EXPECT_EQ(dsu.find(1), dsu.find(3));

  EXPECT_EQ(dsu.find(4), dsu.find(5));
}

TEST(DSUTest, DifferentSetsRemainDifferent) {
  DSU dsu(4);

  dsu.join(1, 2);
  dsu.join(3, 4);

  EXPECT_EQ(dsu.find(1), dsu.find(2));
  EXPECT_EQ(dsu.find(3), dsu.find(4));
  EXPECT_NE(dsu.find(1), dsu.find(3));
}

TEST(DSUTest, JoinSameElementDoesNotBreakSet) {
  DSU dsu(3);

  EXPECT_NO_THROW(dsu.join(1, 1));
  EXPECT_EQ(dsu.find(1), 0u);

  EXPECT_NE(dsu.find(1), dsu.find(2));
}

TEST(DSUTest, RepeatedJoinDoesNotBreakSet) {
  DSU dsu(3);

  dsu.join(1, 2);

  const size_t root = dsu.find(1);

  EXPECT_NO_THROW(dsu.join(1, 2));
  EXPECT_EQ(dsu.find(1), root);
  EXPECT_EQ(dsu.find(2), root);
}

TEST(DSUTest, JoinWorksWithReversedArguments) {
  DSU dsu(3);

  EXPECT_NO_THROW(dsu.join(2, 1));

  EXPECT_EQ(dsu.find(1), dsu.find(2));
  EXPECT_NE(dsu.find(1), dsu.find(3));
}

TEST(DSUTest, JoinWorksWhenArgumentsAreNotRoots) {
  DSU dsu(6);

  dsu.join(1, 2);
  dsu.join(3, 4);
  dsu.join(5, 6);

  dsu.join(2, 4);
  dsu.join(4, 6);

  EXPECT_EQ(dsu.find(1), dsu.find(2));
  EXPECT_EQ(dsu.find(2), dsu.find(3));
  EXPECT_EQ(dsu.find(3), dsu.find(4));
  EXPECT_EQ(dsu.find(4), dsu.find(5));
  EXPECT_EQ(dsu.find(5), dsu.find(6));
}
