// Copyright 2026 Roman Malakhov

#include <gtest/gtest.h>

#include <algorithm>
#include <stdexcept>

#include "../lib_queue_on_list/queue_on_list.h"

TEST(QueueOnListTest, ConstructorCreatesEmptyQueue) {
  QueueOnList<int> queue;

  EXPECT_TRUE(queue.is_empty());
  EXPECT_EQ(queue.count(), 0u);
}

TEST(QueueOnListTest, PushChangesFirstLastAndCount) {
  QueueOnList<int> queue;

  EXPECT_NO_THROW(queue.push(10));
  EXPECT_EQ(queue.show_first(), 10);
  EXPECT_EQ(queue.show_last(), 10);

  EXPECT_NO_THROW(queue.push(20));
  EXPECT_EQ(queue.show_first(), 10);
  EXPECT_EQ(queue.show_last(), 20);
  EXPECT_EQ(queue.count(), 2u);
}

TEST(QueueOnListTest, PopUsesFifoOrder) {
  QueueOnList<int> queue;

  queue.push(1);
  queue.push(2);
  queue.push(3);

  EXPECT_EQ(queue.pop(), 1);
  EXPECT_EQ(queue.pop(), 2);
  EXPECT_EQ(queue.pop(), 3);
  EXPECT_TRUE(queue.is_empty());
  EXPECT_EQ(queue.count(), 0u);
}

TEST(QueueOnListTest, ShowMethodsDoNotRemoveElements) {
  QueueOnList<int> queue;

  queue.push(10);
  queue.push(20);

  EXPECT_EQ(queue.show_first(), 10);
  EXPECT_EQ(queue.show_last(), 20);
  EXPECT_EQ(queue.count(), 2u);
}

TEST(QueueOnListTest, EmptyQueueThrowsOnShowFirst) {
  QueueOnList<int> queue;

  EXPECT_THROW(queue.show_first(), std::out_of_range);
}

TEST(QueueOnListTest, EmptyQueueThrowsOnShowLastAndPop) {
  QueueOnList<int> queue;

  EXPECT_THROW(queue.show_last(), std::out_of_range);
  EXPECT_THROW(queue.pop(), std::out_of_range);
}

TEST(QueueOnListTest, QueueCanBeReusedAfterBecomingEmpty) {
  QueueOnList<int> queue;

  queue.push(1);

  EXPECT_EQ(queue.pop(), 1);
  EXPECT_TRUE(queue.is_empty());

  EXPECT_NO_THROW(queue.push(2));
  EXPECT_NO_THROW(queue.push(3));

  EXPECT_EQ(queue.show_first(), 2);
  EXPECT_EQ(queue.show_last(), 3);
}

TEST(QueueOnListTest, CopyConstructorPreservesQueueOrder) {
  QueueOnList<int> original;

  original.push(1);
  original.push(2);
  original.push(3);

  QueueOnList<int> copy(original);

  EXPECT_EQ(copy.count(), 3u);
  EXPECT_EQ(copy.pop(), 1);
  EXPECT_EQ(copy.pop(), 2);
  EXPECT_EQ(copy.pop(), 3);
}

TEST(QueueOnListTest, CopyAssignmentReplacesOldContents) {
  QueueOnList<int> source;
  source.push(1);
  source.push(2);

  QueueOnList<int> destination;
  destination.push(100);

  destination = source;

  EXPECT_EQ(destination.count(), 2u);
  EXPECT_EQ(destination.pop(), 1);
  EXPECT_EQ(destination.pop(), 2);

  EXPECT_EQ(source.count(), 2u);
  EXPECT_EQ(source.show_first(), 1);
}

TEST(QueueOnListTest, SelfAssignmentAndCopyIndependence) {
  QueueOnList<int> original;

  original.push(1);
  original.push(2);

  original = original;

  EXPECT_EQ(original.count(), 2u);
  EXPECT_EQ(original.show_first(), 1);

  QueueOnList<int> copy(original);

  EXPECT_EQ(original.pop(), 1);
  original.push(3);

  EXPECT_EQ(copy.count(), 2u);
  EXPECT_EQ(copy.pop(), 1);
  EXPECT_EQ(copy.pop(), 2);

  EXPECT_EQ(original.pop(), 2);
  EXPECT_EQ(original.pop(), 3);
}
