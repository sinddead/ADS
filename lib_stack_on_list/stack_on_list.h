// Copyright 2026 Roman Malakhov

#pragma once

#include <cstddef>
#include <stdexcept>

#include "../lib_list/list.h"

template <class T>
class StackOnList {
 private:
  List<T> _list;
  size_t _size;

 public:
  StackOnList() : _size(0) {}

  StackOnList(const StackOnList& other) : _size(0) {
    for (auto it = other._list.begin(); it != other._list.end(); ++it) {
      _list.push_back(*it);
      ++_size;
    }
  }

  StackOnList& operator=(const StackOnList& other) {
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

  T show_last() const {
    if (is_empty()) {
      throw std::out_of_range("stack is empty");
    }

    return *_list.begin();
  }

  void push(const T& value) {
    _list.push_front(value);
    ++_size;
  }

  T pop() {
    if (is_empty()) {
      throw std::out_of_range("stack is empty");
    }

    TNode<T>* head = _list.find(*_list.begin());
    T value = _list.pop(head);

    --_size;
    return value;
  }
};
