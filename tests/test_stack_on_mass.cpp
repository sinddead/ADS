// Copyright 2026 Roman Malakhov

#include <gtest/gtest.h>

#include <algorithm>
#include <stdexcept>

#include "../lib_stack_on_mass/stack_on_mass.h"

TEST(StackOnMassTest, ConstructorThrowsOnZeroCapacity) {
  EXPECT_THROW(StackOnMass<int>(0), std::invalid_argument);
}

TEST(StackOnMassTest, ConstructorCreatesEmptyStack) {
  StackOnMass<int> stack(3);

  EXPECT_TRUE(stack.is_empty());
  EXPECT_FALSE(stack.is_full());
}

TEST(StackOnMassTest, PushChangesTopElement) {
  StackOnMass<int> stack(3);

  EXPECT_NO_THROW(stack.push(10));
  EXPECT_EQ(stack.show_last(), 10);

  EXPECT_NO_THROW(stack.push(20));
  EXPECT_EQ(stack.show_last(), 20);
  EXPECT_FALSE(stack.is_empty());
}

TEST(StackOnMassTest, PopUsesLifoOrder) {
  StackOnMass<int> stack(3);

  stack.push(1);
  stack.push(2);
  stack.push(3);

  EXPECT_EQ(stack.pop(), 3);
  EXPECT_EQ(stack.pop(), 2);
  EXPECT_EQ(stack.pop(), 1);
  EXPECT_TRUE(stack.is_empty());
}

TEST(StackOnMassTest, ShowLastDoesNotRemoveElement) {
  StackOnMass<int> stack(2);

  stack.push(10);
  stack.push(20);

  EXPECT_EQ(stack.show_last(), 20);
  EXPECT_EQ(stack.show_last(), 20);
  EXPECT_EQ(stack.pop(), 20);
  EXPECT_EQ(stack.pop(), 10);
}

TEST(StackOnMassTest, PushThrowsWhenStackIsFull) {
  StackOnMass<int> stack(2);

  stack.push(1);
  stack.push(2);

  EXPECT_TRUE(stack.is_full());
  EXPECT_THROW(stack.push(3), std::out_of_range);
  EXPECT_EQ(stack.show_last(), 2);
}

TEST(StackOnMassTest, EmptyStackThrowsOnPopAndShowLast) {
  StackOnMass<int> stack(2);

  EXPECT_THROW(stack.pop(), std::out_of_range);
  EXPECT_THROW(stack.show_last(), std::out_of_range);
}

TEST(StackOnMassTest, CopyConstructorPreservesElements) {
  StackOnMass<int> original(3);

  original.push(1);
  original.push(2);

  StackOnMass<int> copy(original);

  EXPECT_EQ(copy.pop(), 2);
  EXPECT_EQ(copy.pop(), 1);
  EXPECT_TRUE(copy.is_empty());
}

TEST(StackOnMassTest, CopyIsIndependentFromOriginal) {
  StackOnMass<int> original(3);

  original.push(1);
  original.push(2);

  StackOnMass<int> copy(original);

  EXPECT_EQ(original.pop(), 2);
  EXPECT_NO_THROW(original.push(3));

  EXPECT_EQ(original.show_last(), 3);
  EXPECT_EQ(copy.show_last(), 2);
}

TEST(StackOnMassTest, StackCanBeReusedAfterPop) {
  StackOnMass<int> stack(2);

  stack.push(1);
  stack.push(2);

  EXPECT_EQ(stack.pop(), 2);
  EXPECT_FALSE(stack.is_full());

  EXPECT_NO_THROW(stack.push(3));

  EXPECT_EQ(stack.pop(), 3);
  EXPECT_EQ(stack.pop(), 1);
  EXPECT_TRUE(stack.is_empty());
}
