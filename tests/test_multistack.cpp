// Copyright 2026 Roman Malakhov

#include <gtest/gtest.h>

#include <algorithm>
#include <stdexcept>

#include "../lib_multistack/multistack.h"

TEST(MultistackTest, ConstructorCreatesEmptyMultistack) {
  Multistack<int> stacks(2, 4);

  EXPECT_TRUE(stacks.is_empty());
  EXPECT_FALSE(stacks.is_full());
}

TEST(MultistackTest, ConstructorThrowsOnInvalidArguments) {
  EXPECT_THROW(Multistack<int>(0, 4), std::out_of_range);
  EXPECT_THROW(Multistack<int>(3, 2), std::out_of_range);
}

TEST(MultistackTest, PushAndPopUseLifoOrder) {
  Multistack<int> stacks(1, 3);

  EXPECT_NO_THROW(stacks.push(1, 1));
  EXPECT_NO_THROW(stacks.push(2, 1));
  EXPECT_NO_THROW(stacks.push(3, 1));

  EXPECT_EQ(stacks.pop(1), 3);
  EXPECT_EQ(stacks.pop(1), 2);
  EXPECT_EQ(stacks.pop(1), 1);
  EXPECT_TRUE(stacks.is_empty());
}

TEST(MultistackTest, StacksStoreElementsIndependently) {
  Multistack<int> stacks(2, 4);

  stacks.push(1, 1);
  stacks.push(2, 1);
  stacks.push(10, 2);
  stacks.push(20, 2);

  EXPECT_EQ(stacks.pop(1), 2);
  EXPECT_EQ(stacks.pop(2), 20);
  EXPECT_EQ(stacks.pop(1), 1);
  EXPECT_EQ(stacks.pop(2), 10);
}

TEST(MultistackTest, PushThrowsWhenSelectedStackIsFull) {
  Multistack<int> stacks(2, 4);

  stacks.push(1, 1);
  stacks.push(2, 1);

  EXPECT_THROW(stacks.push(3, 1), std::out_of_range);

  EXPECT_NO_THROW(stacks.push(10, 2));
  EXPECT_EQ(stacks.pop(2), 10);
}

TEST(MultistackTest, IsFullReturnsTrueWhenAllStacksAreFull) {
  Multistack<int> stacks(2, 4);

  stacks.push(1, 1);
  stacks.push(2, 1);
  stacks.push(3, 2);
  stacks.push(4, 2);

  EXPECT_TRUE(stacks.is_full());
  EXPECT_FALSE(stacks.is_empty());
  EXPECT_THROW(stacks.push(5, 1), std::out_of_range);
}

TEST(MultistackTest, PopThrowsWhenSelectedStackIsEmpty) {
  Multistack<int> stacks(2, 4);

  EXPECT_THROW(stacks.pop(1), std::out_of_range);

  stacks.push(10, 2);

  EXPECT_THROW(stacks.pop(1), std::out_of_range);
  EXPECT_EQ(stacks.pop(2), 10);
}

TEST(MultistackTest, PushThrowsOnInvalidStackNumber) {
  Multistack<int> stacks(2, 4);

  EXPECT_THROW(stacks.push(1, 0), std::out_of_range);
  EXPECT_THROW(stacks.push(1, 3), std::out_of_range);
  EXPECT_TRUE(stacks.is_empty());
}

TEST(MultistackTest, PopThrowsOnInvalidStackNumber) {
  Multistack<int> stacks(2, 4);
  stacks.push(1, 1);

  EXPECT_THROW(stacks.pop(0), std::out_of_range);
  EXPECT_THROW(stacks.pop(3), std::out_of_range);

  EXPECT_EQ(stacks.pop(1), 1);
}

TEST(MultistackTest, CopyConstructorCreatesIndependentCopy) {
  Multistack<int> original(2, 4);

  original.push(1, 1);
  original.push(2, 1);
  original.push(10, 2);
  original.push(20, 2);

  Multistack<int> copy(original);

  EXPECT_EQ(original.pop(1), 2);
  EXPECT_NO_THROW(original.push(100, 1));

  EXPECT_EQ(copy.pop(1), 2);
  EXPECT_EQ(copy.pop(1), 1);
  EXPECT_EQ(copy.pop(2), 20);
  EXPECT_EQ(copy.pop(2), 10);
  EXPECT_TRUE(copy.is_empty());

  EXPECT_EQ(original.pop(1), 100);
}

TEST(MultistackTest, StackCanBeReusedAfterPop) {
  Multistack<int> stacks(1, 2);

  stacks.push(1, 1);
  stacks.push(2, 1);

  EXPECT_TRUE(stacks.is_full());
  EXPECT_EQ(stacks.pop(1), 2);
  EXPECT_FALSE(stacks.is_full());

  EXPECT_NO_THROW(stacks.push(3, 1));

  EXPECT_EQ(stacks.pop(1), 3);
  EXPECT_EQ(stacks.pop(1), 1);
  EXPECT_TRUE(stacks.is_empty());
}
