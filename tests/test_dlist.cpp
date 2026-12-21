// Copyright 2026 Roman Malakhov

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <vector>

#include "../lib_dlinkedlist/dlinkedlist.h"

TEST(DLinkedListTest, DefaultConstructorCreatesEmptyList) {
  DLinkedList<int> list;

  EXPECT_TRUE(list.is_empty());
  EXPECT_EQ(list.begin(), list.end());
  EXPECT_EQ(list.find(1), nullptr);
}

TEST(DLinkedListTest, PushFrontAddsElementsToBeginning) {
  DLinkedList<int> list;

  EXPECT_NO_THROW(list.push_front(1));
  EXPECT_NO_THROW(list.push_front(2));

  EXPECT_FALSE(list.is_empty());

  auto it = list.begin();
  ASSERT_NE(it, list.end());
  EXPECT_EQ(*it, 2);

  ++it;
  ASSERT_NE(it, list.end());
  EXPECT_EQ(*it, 1);

  ++it;
  EXPECT_EQ(it, list.end());
}

TEST(DLinkedListTest, PushBackAddsElementsToEnd) {
  DLinkedList<int> list;

  EXPECT_NO_THROW(list.push_back(1));
  EXPECT_NO_THROW(list.push_back(2));
  EXPECT_NO_THROW(list.push_back(3));

  EXPECT_FALSE(list.is_empty());

  auto it = list.begin();
  ASSERT_NE(it, list.end());
  EXPECT_EQ(*it, 1);

  ++it;
  EXPECT_EQ(*it, 2);

  ++it;
  EXPECT_EQ(*it, 3);

  ++it;
  EXPECT_EQ(it, list.end());
}

TEST(DLinkedListTest, PushFrontAndPushBackSetPrevLinksCorrectly) {
  DLinkedList<int> list;
  list.push_back(2);
  list.push_front(1);
  list.push_back(3);

  DNode<int>* first = list.find(1);
  DNode<int>* second = list.find(2);
  DNode<int>* third = list.find(3);

  ASSERT_NE(first, nullptr);
  ASSERT_NE(second, nullptr);
  ASSERT_NE(third, nullptr);

  EXPECT_EQ(first->prev, nullptr);
  EXPECT_EQ(first->next, second);

  EXPECT_EQ(second->prev, first);
  EXPECT_EQ(second->next, third);

  EXPECT_EQ(third->prev, second);
  EXPECT_EQ(third->next, nullptr);
}

TEST(DLinkedListTest, FindReturnsExistingElementAndNullptrForMissingElement) {
  DLinkedList<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(30);

  DNode<int>* node = list.find(20);

  ASSERT_NE(node, nullptr);
  EXPECT_EQ(node->data, 20);
  EXPECT_EQ(list.find(40), nullptr);
}

TEST(DLinkedListTest, InsertThrowsWhenNodeIsNullptr) {
  DLinkedList<int> list;

  EXPECT_THROW(list.insert(nullptr, 10), std::invalid_argument);
  EXPECT_TRUE(list.is_empty());
}

TEST(DLinkedListTest, InsertAfterHeadSetsBothLinksCorrectly) {
  DLinkedList<int> list;
  list.push_back(1);
  list.push_back(3);

  DNode<int>* first = list.find(1);
  DNode<int>* last = list.find(3);
  ASSERT_NE(first, nullptr);
  ASSERT_NE(last, nullptr);

  EXPECT_NO_THROW(list.insert(first, 2));

  DNode<int>* inserted = list.find(2);
  ASSERT_NE(inserted, nullptr);

  EXPECT_EQ(first->next, inserted);
  EXPECT_EQ(inserted->prev, first);
  EXPECT_EQ(inserted->next, last);
  EXPECT_EQ(last->prev, inserted);
}

TEST(DLinkedListTest, InsertAfterTailCorrectlyUpdatesTail) {
  DLinkedList<int> list;
  list.push_back(1);
  list.push_back(2);

  DNode<int>* old_tail = list.find(2);
  ASSERT_NE(old_tail, nullptr);

  EXPECT_NO_THROW(list.insert(old_tail, 3));
  EXPECT_NO_THROW(list.push_back(4));

  std::vector<int> values;
  for (auto it = list.begin(); it != list.end(); ++it) {
    values.push_back(*it);
  }

  EXPECT_EQ(values, (std::vector<int>{1, 2, 3, 4}));
}

TEST(DLinkedListTest, PopThrowsWhenNodeIsNullptr) {
  DLinkedList<int> list;
  list.push_back(1);

  EXPECT_THROW(list.pop(nullptr), std::invalid_argument);

  ASSERT_NE(list.find(1), nullptr);
  EXPECT_EQ(*list.begin(), 1);
}

TEST(DLinkedListTest, PopRemovesHead) {
  DLinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  DNode<int>* node = list.find(1);
  ASSERT_NE(node, nullptr);

  EXPECT_EQ(list.pop(node), 1);
  EXPECT_EQ(list.find(1), nullptr);

  DNode<int>* new_head = list.find(2);
  ASSERT_NE(new_head, nullptr);

  EXPECT_EQ(new_head->prev, nullptr);
  EXPECT_EQ(*list.begin(), 2);
}

TEST(DLinkedListTest, PopRemovesMiddleElementAndRestoresLinks) {
  DLinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  DNode<int>* node = list.find(2);
  ASSERT_NE(node, nullptr);

  EXPECT_EQ(list.pop(node), 2);
  EXPECT_EQ(list.find(2), nullptr);

  DNode<int>* first = list.find(1);
  DNode<int>* last = list.find(3);

  ASSERT_NE(first, nullptr);
  ASSERT_NE(last, nullptr);

  EXPECT_EQ(first->next, last);
  EXPECT_EQ(last->prev, first);
}

TEST(DLinkedListTest, PopRemovesTailAndAllowsFurtherPushBack) {
  DLinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  DNode<int>* node = list.find(3);
  ASSERT_NE(node, nullptr);

  EXPECT_EQ(list.pop(node), 3);
  EXPECT_EQ(list.find(3), nullptr);
  EXPECT_NO_THROW(list.push_back(4));

  DNode<int>* second = list.find(2);
  DNode<int>* fourth = list.find(4);

  ASSERT_NE(second, nullptr);
  ASSERT_NE(fourth, nullptr);

  EXPECT_EQ(second->next, fourth);
  EXPECT_EQ(fourth->prev, second);
  EXPECT_EQ(fourth->next, nullptr);
}

TEST(DLinkedListTest, PopOnlyElementMakesListEmpty) {
  DLinkedList<int> list;
  list.push_back(1);

  DNode<int>* node = list.find(1);
  ASSERT_NE(node, nullptr);

  EXPECT_EQ(list.pop(node), 1);
  EXPECT_TRUE(list.is_empty());
  EXPECT_EQ(list.begin(), list.end());
  EXPECT_EQ(list.find(1), nullptr);
}

TEST(DLinkedListTest, IteratorSupportsIncrementOperators) {
  DLinkedList<int> list;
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

TEST(DLinkedListTest, IteratorSupportsForwardAdvanceOperators) {
  DLinkedList<int> list;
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
}

TEST(DLinkedListTest, IteratorSupportsPrefixAndPostfixDecrement) {
  DLinkedList<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(30);

  auto it = list.end();

  --it;
  EXPECT_EQ(*it, 30);

  auto old = it--;
  EXPECT_EQ(*old, 30);
  EXPECT_EQ(*it, 20);

  --it;
  EXPECT_EQ(*it, 10);

  EXPECT_NO_THROW(--it);
  EXPECT_EQ(*it, 10);
  EXPECT_EQ(it, list.begin());
}

TEST(DLinkedListTest, IteratorSupportsBackwardAdvanceOperators) {
  DLinkedList<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(30);

  auto it = list.end();

  it -= 2;
  EXPECT_EQ(*it, 20);

  auto previous = it - 1;
  EXPECT_EQ(*previous, 10);
  EXPECT_EQ(*it, 20);

  it -= 100;
  EXPECT_EQ(*it, 10);
  EXPECT_EQ(it, list.begin());
}

TEST(DLinkedListTest, IteratorSupportsDereferenceArrowAndThrowsAtEnd) {
  DLinkedList<std::string> list;
  list.push_back("abc");

  auto it = list.begin();

  EXPECT_EQ(*it, "abc");
  EXPECT_EQ(it->size(), 3u);

  *it = "changed";
  EXPECT_EQ(*list.begin(), "changed");

  auto end = list.end();
  EXPECT_THROW(*end, std::out_of_range);

  DLinkedList<int>::Iterator default_iterator;
  EXPECT_NO_THROW(--default_iterator);
}
