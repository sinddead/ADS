// Copyright 2026 Roman Malakhov

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <vector>

#include "../lib_list/list.h"

TEST(ListTest, DefaultConstructorCreatesEmptyList) {
  List<int> list;

  EXPECT_TRUE(list.is_empty());
  EXPECT_EQ(list.begin(), list.end());
  EXPECT_EQ(list.find(1), nullptr);
}

TEST(ListTest, PushFrontAddsElementsToBeginning) {
  List<int> list;

  EXPECT_NO_THROW(list.push_front(1));
  EXPECT_NO_THROW(list.push_front(2));

  EXPECT_FALSE(list.is_empty());

  std::vector<int> values;
  for (auto it = list.begin(); it != list.end(); ++it) {
    values.push_back(*it);
  }

  EXPECT_EQ(values, (std::vector<int>{2, 1}));
}

TEST(ListTest, PushBackAddsElementsToEnd) {
  List<int> list;

  EXPECT_NO_THROW(list.push_back(1));
  EXPECT_NO_THROW(list.push_back(2));
  EXPECT_NO_THROW(list.push_back(3));

  EXPECT_FALSE(list.is_empty());

  std::vector<int> values;
  for (auto it = list.begin(); it != list.end(); ++it) {
    values.push_back(*it);
  }

  EXPECT_EQ(values, (std::vector<int>{1, 2, 3}));
}

TEST(ListTest, MixedPushFrontAndPushBackKeepsCorrectOrder) {
  List<int> list;

  list.push_back(2);
  list.push_front(1);
  list.push_back(3);
  list.push_front(0);

  std::vector<int> values;
  for (auto it = list.begin(); it != list.end(); ++it) {
    values.push_back(*it);
  }

  EXPECT_EQ(values, (std::vector<int>{0, 1, 2, 3}));
}

TEST(ListTest, FindReturnsExistingElementAndNullptrForMissingElement) {
  List<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(30);

  TNode<int>* node = list.find(20);

  ASSERT_NE(node, nullptr);
  EXPECT_EQ(node->data, 20);
  EXPECT_EQ(list.find(40), nullptr);
}

TEST(ListTest, InsertThrowsWhenNodeIsNullptr) {
  List<int> list;

  EXPECT_THROW(list.insert(nullptr, 10), std::invalid_argument);
  EXPECT_TRUE(list.is_empty());
}

TEST(ListTest, InsertAfterHeadPlacesElementInCorrectPosition) {
  List<int> list;
  list.push_back(1);
  list.push_back(3);

  TNode<int>* node = list.find(1);
  ASSERT_NE(node, nullptr);

  EXPECT_NO_THROW(list.insert(node, 2));

  std::vector<int> values;
  for (auto it = list.begin(); it != list.end(); ++it) {
    values.push_back(*it);
  }

  EXPECT_EQ(values, (std::vector<int>{1, 2, 3}));
}

TEST(ListTest, InsertAfterTailCorrectlyUpdatesTail) {
  List<int> list;
  list.push_back(1);
  list.push_back(2);

  TNode<int>* old_tail = list.find(2);
  ASSERT_NE(old_tail, nullptr);

  EXPECT_NO_THROW(list.insert(old_tail, 3));
  EXPECT_NO_THROW(list.push_back(4));

  std::vector<int> values;
  for (auto it = list.begin(); it != list.end(); ++it) {
    values.push_back(*it);
  }

  EXPECT_EQ(values, (std::vector<int>{1, 2, 3, 4}));
}

TEST(ListTest, PopThrowsWhenNodeIsNullptr) {
  List<int> list;
  list.push_back(1);

  EXPECT_THROW(list.pop(nullptr), std::invalid_argument);

  ASSERT_NE(list.find(1), nullptr);
  EXPECT_EQ(*list.begin(), 1);
}

TEST(ListTest, PopRemovesHead) {
  List<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  TNode<int>* node = list.find(1);
  ASSERT_NE(node, nullptr);

  EXPECT_EQ(list.pop(node), 1);
  EXPECT_EQ(list.find(1), nullptr);

  std::vector<int> values;
  for (auto it = list.begin(); it != list.end(); ++it) {
    values.push_back(*it);
  }

  EXPECT_EQ(values, (std::vector<int>{2, 3}));
}

TEST(ListTest, PopRemovesMiddleElement) {
  List<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  TNode<int>* node = list.find(2);
  ASSERT_NE(node, nullptr);

  EXPECT_EQ(list.pop(node), 2);
  EXPECT_EQ(list.find(2), nullptr);

  std::vector<int> values;
  for (auto it = list.begin(); it != list.end(); ++it) {
    values.push_back(*it);
  }

  EXPECT_EQ(values, (std::vector<int>{1, 3}));
}

TEST(ListTest, PopRemovesTailAndAllowsFurtherPushBack) {
  List<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  TNode<int>* node = list.find(3);
  ASSERT_NE(node, nullptr);

  EXPECT_EQ(list.pop(node), 3);
  EXPECT_EQ(list.find(3), nullptr);
  EXPECT_NO_THROW(list.push_back(4));

  std::vector<int> values;
  for (auto it = list.begin(); it != list.end(); ++it) {
    values.push_back(*it);
  }

  EXPECT_EQ(values, (std::vector<int>{1, 2, 4}));
}

TEST(ListTest, PopOnlyElementMakesListEmpty) {
  List<int> list;
  list.push_back(1);

  TNode<int>* node = list.find(1);
  ASSERT_NE(node, nullptr);

  EXPECT_EQ(list.pop(node), 1);
  EXPECT_TRUE(list.is_empty());
  EXPECT_EQ(list.begin(), list.end());
  EXPECT_EQ(list.find(1), nullptr);
}

TEST(ListTest, PopThrowsWhenNodeBelongsToAnotherList) {
  List<int> first;
  List<int> second;

  first.push_back(1);
  second.push_back(2);

  TNode<int>* foreign_node = second.find(2);
  ASSERT_NE(foreign_node, nullptr);

  EXPECT_THROW(first.pop(foreign_node), std::invalid_argument);

  ASSERT_NE(first.find(1), nullptr);
  ASSERT_NE(second.find(2), nullptr);
  EXPECT_EQ(*first.begin(), 1);
  EXPECT_EQ(*second.begin(), 2);
}

TEST(ListTest, IteratorSupportsIncrementOperators) {
  List<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(30);

  auto it = list.begin();

  EXPECT_EQ(*it, 10);

  ++it;
  EXPECT_EQ(*it, 20);

  auto old = it++;
  EXPECT_EQ(*old, 20);
  EXPECT_EQ(*it, 30);

  ++it;
  EXPECT_EQ(it, list.end());

  EXPECT_NO_THROW(++it);
  EXPECT_EQ(it, list.end());
}

TEST(ListTest, IteratorSupportsAdvanceOperatorsAndThrowsAtEnd) {
  List<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(30);

  auto it = list.begin();

  it += 2;
  EXPECT_EQ(*it, 30);

  auto advanced = list.begin() + 1;
  EXPECT_EQ(*advanced, 20);

  advanced += 100;
  EXPECT_EQ(advanced, list.end());

  auto end = list.end();
  EXPECT_THROW(*end, std::out_of_range);
}
