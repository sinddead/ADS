// Copyright 2026 Malakhov Roman

#pragma once

#include <cstddef>
#include <stdexcept>

template <class T>
struct TNode {
  T data;
  TNode* next;

  explicit TNode(const T& value, TNode* next_node = nullptr)
      : data(value), next(next_node) {}
};

template <class T>
class List {
 private:
  TNode<T>* _head;
  TNode<T>* _tail;
  size_t _size;

 public:
  class Iterator {
   private:
    TNode<T>* _node;

   public:
    explicit Iterator(TNode<T>* node = nullptr) : _node(node) {}
    Iterator(const Iterator& other) = default;
    Iterator& operator=(const Iterator& other) = default;

    T& operator*() const {
      if (_node == nullptr) throw std::out_of_range("iterator is at the end");
      return _node->data;
    }
    T* operator->() const { return &(**this); }

    bool operator==(const Iterator& other) const {
      return _node == other._node;
    }
    bool operator!=(const Iterator& other) const {
      return _node != other._node;
    }

    Iterator& operator++() {
      if (_node != nullptr) _node = _node->next;
      return *this;
    }
    Iterator operator++(int) {
      Iterator old(*this);
      ++(*this);
      return old;
    }
    Iterator& operator+=(size_t count) {
      for (size_t i = 0; i < count && _node != nullptr; i++)
        _node = _node->next;
      return *this;
    }
    Iterator operator+(size_t count) const {
      Iterator result(*this);
      result += count;
      return result;
    }
  };

  List() : _head(nullptr), _tail(nullptr), _size(0) {}
  ~List();

  List(const List&) = delete;
  List& operator=(const List&) = delete;

  inline bool is_empty() const noexcept { return _size == 0; }

  inline Iterator begin() const noexcept { return Iterator(_head); }
  inline Iterator end() const noexcept { return Iterator(nullptr); }

  void push_front(const T& value);
  void push_back(const T& value);
  void insert(TNode<T>* node, const T& value);
  T pop(TNode<T>* node);
  TNode<T>* find(const T& value) const;
};

template <class T>
List<T>::~List() {
  while (_head != nullptr) {
    TNode<T>* next = _head->next;
    delete _head;
    _head = next;
  }
}

template <class T>
void List<T>::push_front(const T& value) {
  TNode<T>* node = new TNode<T>(value, _head);
  _head = node;
  if (_tail == nullptr) _tail = node;
  _size++;
}

template <class T>
void List<T>::push_back(const T& value) {
  TNode<T>* node = new TNode<T>(value);
  if (is_empty()) {
    _head = node;
  } else {
    _tail->next = node;
  }
  _tail = node;
  _size++;
}

template <class T>
void List<T>::insert(TNode<T>* node, const T& value) {
  if (node == nullptr) throw std::invalid_argument("node is null");
  TNode<T>* new_node = new TNode<T>(value, node->next);
  node->next = new_node;
  if (node == _tail) _tail = new_node;
  _size++;
}

template <class T>
T List<T>::pop(TNode<T>* node) {
  if (node == nullptr) throw std::invalid_argument("node is null");

  TNode<T>* previous = nullptr;
  TNode<T>* current = _head;

  while (current != nullptr && current != node) {
    previous = current;
    current = current->next;
  }

  if (current == nullptr)
    throw std::invalid_argument("node is not in the list");

  T value = current->data;

  if (previous == nullptr) {
    _head = current->next;
  } else {
    previous->next = current->next;
  }

  if (current == _tail) {
    _tail = previous;
  }

  delete current;
  --_size;

  return value;
}

template <class T>
TNode<T>* List<T>::find(const T& value) const {
  for (TNode<T>* cur = _head; cur != nullptr; cur = cur->next) {
    if (cur->data == value) return cur;
  }
  return nullptr;
}
