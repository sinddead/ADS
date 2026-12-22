// Copyright 2026 Roman Malakhov

#include <gtest/gtest.h>

#include <algorithm>
#include <stdexcept>

#include "../lib_queue/Queue.h"

TEST(QueueOnMassTest, ConstructorChecksCapacityAndCreatesEmptyQueue) {
  EXPECT_THROW(QueueOnMass<int>(0), std::invalid_argument);

  QueueOnMass<int> queue(2);

  EXPECT_TRUE(queue.is_empty());
  EXPECT_FALSE(queue.is_full());
  EXPECT_EQ(queue.count(), 0u);
}

TEST(QueueOnMassTest, PushChangesFirstLastAndCount) {
  QueueOnMass<int> queue(3);

  EXPECT_NO_THROW(queue.push(10));
  EXPECT_EQ(queue.show_first(), 10);
  EXPECT_EQ(queue.show_last(), 10);

  EXPECT_NO_THROW(queue.push(20));
  EXPECT_EQ(queue.show_first(), 10);
  EXPECT_EQ(queue.show_last(), 20);
  EXPECT_EQ(queue.count(), 2u);
}

TEST(QueueOnMassTest, PopUsesFifoOrder) {
  QueueOnMass<int> queue(3);

  queue.push(1);
  queue.push(2);
  queue.push(3);

  EXPECT_EQ(queue.pop(), 1);
  EXPECT_EQ(queue.pop(), 2);
  EXPECT_EQ(queue.pop(), 3);
  EXPECT_TRUE(queue.is_empty());
}

TEST(QueueOnMassTest, ShowMethodsDoNotRemoveElements) {
  QueueOnMass<int> queue(3);

  queue.push(10);
  queue.push(20);

  EXPECT_EQ(queue.show_first(), 10);
  EXPECT_EQ(queue.show_last(), 20);
  EXPECT_EQ(queue.count(), 2u);
}

TEST(QueueOnMassTest, PushThrowsWhenQueueIsFull) {
  QueueOnMass<int> queue(2);

  queue.push(1);
  queue.push(2);

  EXPECT_TRUE(queue.is_full());
  EXPECT_THROW(queue.push(3), std::out_of_range);

  EXPECT_EQ(queue.count(), 2u);
  EXPECT_EQ(queue.show_last(), 2);
}

TEST(QueueOnMassTest, EmptyQueueThrowsOnOperations) {
  QueueOnMass<int> queue(2);

  EXPECT_THROW(queue.pop(), std::out_of_range);
  EXPECT_THROW(queue.show_first(), std::out_of_range);
  EXPECT_THROW(queue.show_last(), std::out_of_range);
}

TEST(QueueOnMassTest, CircularBufferWorksAfterPopAndPush) {
  QueueOnMass<int> queue(3);

  queue.push(1);
  queue.push(2);
  queue.push(3);

  EXPECT_EQ(queue.pop(), 1);
  EXPECT_EQ(queue.pop(), 2);

  EXPECT_NO_THROW(queue.push(4));
  EXPECT_NO_THROW(queue.push(5));

  EXPECT_TRUE(queue.is_full());
  EXPECT_EQ(queue.show_first(), 3);
  EXPECT_EQ(queue.show_last(), 5);

  EXPECT_EQ(queue.pop(), 3);
  EXPECT_EQ(queue.pop(), 4);
  EXPECT_EQ(queue.pop(), 5);
  EXPECT_TRUE(queue.is_empty());
}

TEST(QueueOnMassTest, CopyConstructorPreservesCircularQueueOrder) {
  QueueOnMass<int> original(3);

  original.push(1);
  original.push(2);
  original.push(3);

  EXPECT_EQ(original.pop(), 1);
  original.push(4);

  QueueOnMass<int> copy(original);

  EXPECT_EQ(copy.count(), 3u);
  EXPECT_EQ(copy.show_first(), 2);
  EXPECT_EQ(copy.show_last(), 4);

  EXPECT_EQ(copy.pop(), 2);
  EXPECT_EQ(copy.pop(), 3);
  EXPECT_EQ(copy.pop(), 4);
}

TEST(QueueOnMassTest, CopyAssignmentReplacesOldContents) {
  QueueOnMass<int> source(3);

  source.push(1);
  source.push(2);
  source.push(3);

  EXPECT_EQ(source.pop(), 1);
  source.push(4);

  QueueOnMass<int> destination(1);
  destination.push(100);

  destination = source;

  EXPECT_EQ(destination.count(), 3u);
  EXPECT_EQ(destination.pop(), 2);
  EXPECT_EQ(destination.pop(), 3);
  EXPECT_EQ(destination.pop(), 4);

  EXPECT_EQ(source.show_first(), 2);
}

TEST(QueueOnMassTest, SelfAssignmentAndCopyIndependence) {
  QueueOnMass<int> original(3);

  original.push(1);
  original.push(2);

  original = original;

  EXPECT_EQ(original.count(), 2u);
  EXPECT_EQ(original.show_first(), 1);

  QueueOnMass<int> copy(original);

  EXPECT_EQ(original.pop(), 1);
  original.push(3);

  EXPECT_EQ(copy.count(), 2u);
  EXPECT_EQ(copy.pop(), 1);
  EXPECT_EQ(copy.pop(), 2);

  EXPECT_EQ(original.pop(), 2);
  EXPECT_EQ(original.pop(), 3);
}
