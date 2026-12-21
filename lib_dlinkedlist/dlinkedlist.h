// Copyright 2026 Malakhov Roman

#pragma once

#include <cstddef>
#include <stdexcept>

template <class T>
struct DNode {
  T data;
  DNode* next;
  DNode* prev;

  explicit DNode(const T& value, DNode* next_node = nullptr,
                 DNode* prev_node = nullptr)
      : data(value), next(next_node), prev(prev_node) {}
};

template <class T>
class DLinkedList {
 private:
  DNode<T>* _head;
  DNode<T>* _tail;
  size_t _size;

 public:
  class Iterator {
   private:
    DNode<T>* _node;
    const DLinkedList* _list;

   public:
    Iterator() : _node(nullptr), _list(nullptr) {}
    Iterator(DNode<T>* node, const DLinkedList* list)
        : _node(node), _list(list) {}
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

    Iterator& operator--() {
      if (_list == nullptr) return *this;
      if (_node == nullptr) {
        _node = _list->_tail;
      } else if (_node->prev != nullptr) {
        _node = _node->prev;
      }
      return *this;
    }
    Iterator operator--(int) {
      Iterator old(*this);
      --(*this);
      return old;
    }
    Iterator& operator-=(size_t count) {
      for (size_t i = 0; i < count; i++) {
        Iterator prev(*this);
        --(*this);
        if (*this == prev) break;
      }
      return *this;
    }
    Iterator operator-(size_t count) const {
      Iterator result(*this);
      result -= count;
      return result;
    }
  };

  DLinkedList() : _head(nullptr), _tail(nullptr), _size(0) {}
  ~DLinkedList();

  DLinkedList(const DLinkedList&) = delete;
  DLinkedList& operator=(const DLinkedList&) = delete;

  inline bool is_empty() const noexcept { return _size == 0; }

  inline Iterator begin() const noexcept { return Iterator(_head, this); }
  inline Iterator end() const noexcept { return Iterator(nullptr, this); }

  void push_front(const T& value);
  void push_back(const T& value);
  void insert(DNode<T>* node, const T& value);
  T pop(DNode<T>* node);
  DNode<T>* find(const T& value) const;
};

template <class T>
DLinkedList<T>::~DLinkedList() {
  while (_head != nullptr) {
    DNode<T>* next = _head->next;
    delete _head;
    _head = next;
  }
}

template <class T>
void DLinkedList<T>::push_front(const T& value) {
  DNode<T>* node = new DNode<T>(value, _head);
  if (_head != nullptr) {
    _head->prev = node;
  } else {
    _tail = node;
  }
  _head = node;
  _size++;
}

template <class T>
void DLinkedList<T>::push_back(const T& value) {
  DNode<T>* node = new DNode<T>(value, nullptr, _tail);
  if (_tail != nullptr) {
    _tail->next = node;
  } else {
    _head = node;
  }
  _tail = node;
  _size++;
}

template <class T>
void DLinkedList<T>::insert(DNode<T>* node, const T& value) {
  if (node == nullptr) throw std::invalid_argument("node is null");
  DNode<T>* new_node = new DNode<T>(value, node->next, node);
  if (node->next != nullptr) {
    node->next->prev = new_node;
  } else {
    _tail = new_node;
  }
  node->next = new_node;
  _size++;
}

template <class T>
T DLinkedList<T>::pop(DNode<T>* node) {
  if (node == nullptr) throw std::invalid_argument("node is null");

  T value = node->data;

  if (node->prev != nullptr) {
    node->prev->next = node->next;
  } else {
    _head = node->next;
  }

  if (node->next != nullptr) {
    node->next->prev = node->prev;
  } else {
    _tail = node->prev;
  }

  delete node;
  --_size;

  return value;
}

template <class T>
DNode<T>* DLinkedList<T>::find(const T& value) const {
  for (DNode<T>* cur = _head; cur != nullptr; cur = cur->next) {
    if (cur->data == value) return cur;
  }
  return nullptr;
}
