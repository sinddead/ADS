// Copyright 2024 Roman Malakhov

#ifndef LIB_STACK_ON_MASS_STACK_ON_MASS_H_
#define LIB_STACK_ON_MASS_STACK_ON_MASS_H_

#include <cstddef>
#include <stdexcept>

template <class T>
class StackOnMass {
 private:
  T* _data;
  int _top;
  size_t _size;

 public:
  explicit StackOnMass(size_t);
  StackOnMass(const StackOnMass&);
  ~StackOnMass() { delete[] _data; }
  inline bool is_full() const noexcept {
    return _top == static_cast<int>(_size) - 1;
  }
  inline bool is_empty() const noexcept { return _top == -1; }
  inline T show_last() const noexcept { return _data[_top]; }

  T pop();
  void push(T);
};

template <class T>
StackOnMass<T>::StackOnMass(size_t size) : _top(-1), _size(size) {
  _data = new T[_size];
}

template <class T>
StackOnMass<T>::StackOnMass(const StackOnMass& other) {
  _data = new T[other._size];
  for (int i = 0; i <= other._top; i++) _data[i] = other._data[i];
  _top = other._top;
  _size = other._size;
}

template <class T>
T StackOnMass<T>::pop() {
  if (is_empty()) throw std::out_of_range("");
  T tmp = _data[_top];
  _top--;
  return tmp;
}

template <class T>
void StackOnMass<T>::push(T val) {
  if (is_full()) throw std::out_of_range("");
  _top++;
  _data[_top] = val;
}

#endif  // LIB_STACK_ON_MASS_STACK_ON_MASS_H_
