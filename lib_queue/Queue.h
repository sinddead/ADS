// Copyright 2024 Roman Malakhov

#pragma once

#include <cstddef>
#include <stdexcept>

template <class T>
class QueueOnMass {
 private:
  T* _data;
  size_t _head;
  size_t _count;
  size_t _size;

 public:
  explicit QueueOnMass(size_t);
  QueueOnMass(const QueueOnMass&);
  QueueOnMass& operator=(const QueueOnMass&);
  ~QueueOnMass() { delete[] _data; }

  inline bool is_full() const noexcept { return _count == _size; }
  inline bool is_empty() const noexcept { return _count == 0; }
  inline size_t count() const noexcept { return _count; }

  T show_first() const;
  T show_last() const;

  T pop();
  void push(T);
};

template <class T>
QueueOnMass<T>::QueueOnMass(size_t size) : _head(0), _count(0), _size(size) {
  if (_size == 0)
    throw std::invalid_argument("queue capacity must be positive");

  _data = new T[_size];
}

template <class T>
QueueOnMass<T>::QueueOnMass(const QueueOnMass& other)
    : _head(0), _count(other._count), _size(other._size) {
  _data = new T[_size];
  for (size_t i = 0; i < _count; i++)
    _data[i] = other._data[(other._head + i) % other._size];
}

template <class T>
QueueOnMass<T>& QueueOnMass<T>::operator=(const QueueOnMass& other) {
  if (this == &other) return *this;
  T* tmp = new T[other._size];
  for (size_t i = 0; i < other._count; i++)
    tmp[i] = other._data[(other._head + i) % other._size];
  delete[] _data;
  _data = tmp;
  _head = 0;
  _count = other._count;
  _size = other._size;
  return *this;
}

template <class T>
T QueueOnMass<T>::show_first() const {
  if (is_empty()) throw std::out_of_range("queue is empty");
  return _data[_head];
}

template <class T>
T QueueOnMass<T>::show_last() const {
  if (is_empty()) throw std::out_of_range("queue is empty");
  return _data[(_head + _count - 1) % _size];
}

template <class T>
T QueueOnMass<T>::pop() {
  if (is_empty()) throw std::out_of_range("queue is empty");
  T tmp = _data[_head];
  _head = (_head + 1) % _size;
  _count--;
  return tmp;
}

template <class T>
void QueueOnMass<T>::push(T val) {
  if (is_full()) throw std::out_of_range("queue is full");
  _data[(_head + _count) % _size] = val;
  _count++;
}
