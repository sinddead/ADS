// Copyright 2026 Roman Malakhov

#include <gtest/gtest.h>

#include <algorithm>
#include <stdexcept>

#include "../lib_stack_on_list/stack_on_list.h"

TEST(StackOnListTest, ConstructorCreatesEmptyStack) {
  StackOnList<int> stack;

  EXPECT_TRUE(stack.is_empty());
  EXPECT_EQ(stack.count(), 0u);
}

TEST(StackOnListTest, PushChangesTopElementAndCount) {
  StackOnList<int> stack;

  EXPECT_NO_THROW(stack.push(10));
  EXPECT_EQ(stack.show_last(), 10);
  EXPECT_EQ(stack.count(), 1u);

  EXPECT_NO_THROW(stack.push(20));
  EXPECT_EQ(stack.show_last(), 20);
  EXPECT_EQ(stack.count(), 2u);
}

TEST(StackOnListTest, PopUsesLifoOrder) {
  StackOnList<int> stack;

  stack.push(1);
  stack.push(2);
  stack.push(3);

  EXPECT_EQ(stack.pop(), 3);
  EXPECT_EQ(stack.pop(), 2);
  EXPECT_EQ(stack.pop(), 1);
  EXPECT_TRUE(stack.is_empty());
  EXPECT_EQ(stack.count(), 0u);
}

TEST(StackOnListTest, ShowLastDoesNotRemoveElement) {
  StackOnList<int> stack;

  stack.push(10);
  stack.push(20);

  EXPECT_EQ(stack.show_last(), 20);
  EXPECT_EQ(stack.count(), 2u);
  EXPECT_EQ(stack.pop(), 20);
}

TEST(StackOnListTest, EmptyStackThrowsOnPopAndShowLast) {
  StackOnList<int> stack;

  EXPECT_THROW(stack.pop(), std::out_of_range);
  EXPECT_THROW(stack.show_last(), std::out_of_range);
}

TEST(StackOnListTest, StackCanBeReusedAfterBecomingEmpty) {
  StackOnList<int> stack;

  stack.push(1);

  EXPECT_EQ(stack.pop(), 1);
  EXPECT_TRUE(stack.is_empty());

  EXPECT_NO_THROW(stack.push(2));

  EXPECT_EQ(stack.count(), 1u);
  EXPECT_EQ(stack.show_last(), 2);
}

TEST(StackOnListTest, CopyConstructorPreservesStackOrder) {
  StackOnList<int> original;

  original.push(1);
  original.push(2);
  original.push(3);

  StackOnList<int> copy(original);

  EXPECT_EQ(copy.count(), 3u);
  EXPECT_EQ(copy.pop(), 3);
  EXPECT_EQ(copy.pop(), 2);
  EXPECT_EQ(copy.pop(), 1);
}

TEST(StackOnListTest, CopyAssignmentReplacesOldContents) {
  StackOnList<int> source;
  source.push(1);
  source.push(2);

  StackOnList<int> destination;
  destination.push(100);

  destination = source;

  EXPECT_EQ(destination.count(), 2u);
  EXPECT_EQ(destination.pop(), 2);
  EXPECT_EQ(destination.pop(), 1);

  EXPECT_EQ(source.count(), 2u);
  EXPECT_EQ(source.show_last(), 2);
}

TEST(StackOnListTest, SelfAssignmentDoesNotChangeStack) {
  StackOnList<int> stack;

  stack.push(1);
  stack.push(2);

  stack = stack;

  EXPECT_EQ(stack.count(), 2u);
  EXPECT_EQ(stack.show_last(), 2);
  EXPECT_EQ(stack.pop(), 2);
  EXPECT_EQ(stack.pop(), 1);
}

TEST(StackOnListTest, CopyIsIndependentFromOriginal) {
  StackOnList<int> original;

  original.push(1);
  original.push(2);

  StackOnList<int> copy(original);

  EXPECT_EQ(original.pop(), 2);
  original.push(3);

  EXPECT_EQ(original.show_last(), 3);
  EXPECT_EQ(copy.show_last(), 2);
  EXPECT_EQ(copy.count(), 2u);
}
