// Copyright 2026 Roman Malakhov

#pragma once

#include <cstddef>
#include <stdexcept>

#include "../lib_list/list.h"

template <class T>
class QueueOnList {
 private:
  List<T> _list;
  size_t _size;

 public:
  QueueOnList() : _size(0) {}

  QueueOnList(const QueueOnList& other) : _size(0) {
    for (auto it = other._list.begin(); it != other._list.end(); ++it) {
      _list.push_back(*it);
      ++_size;
    }
  }

  QueueOnList& operator=(const QueueOnList& other) {
    if (this == &other) return *this;

    while (!is_empty()) {
      pop();
    }

    for (auto it = other._list.begin(); it != other._list.end(); ++it) {
      _list.push_back(*it);
      ++_size;
    }

    return *this;
  }

  inline bool is_empty() const noexcept { return _size == 0; }

  inline size_t count() const noexcept { return _size; }

  T show_first() const {
    if (is_empty()) {
      throw std::out_of_range("queue is empty");
    }

    return *_list.begin();
  }

  T show_last() const {
    if (is_empty()) {
      throw std::out_of_range("queue is empty");
    }

    auto current = _list.begin();
    auto last = current;

    while (current != _list.end()) {
      last = current;
      ++current;
    }

    return *last;
  }

  void push(const T& value) {
    _list.push_back(value);
    ++_size;
  }

  T pop() {
    if (is_empty()) {
      throw std::out_of_range("queue is empty");
    }

    TNode<T>* head = _list.find(*_list.begin());
    T value = _list.pop(head);

    --_size;
    return value;
  }
};
