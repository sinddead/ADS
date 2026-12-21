// Copyright 2024 Roman Malakhov

#ifndef LIB_MULTISTACK_MULTISTACK_H_
#define LIB_MULTISTACK_MULTISTACK_H_

#include <cstddef>
#include <stdexcept>

template <class T>
class Multistack {
 private:
  T* _data;
  int* _tops;
  int* _L;
  int* _R;
  size_t _size;
  size_t _amount_stacks;
  size_t _count_elems;

 public:
  Multistack(size_t, size_t);
  Multistack(const Multistack&);
  ~Multistack() {
    delete[] _data;
    delete[] _tops;
    delete[] _L;
    delete[] _R;
  }
  inline bool is_full() const noexcept { return _count_elems == _size; }
  inline bool is_empty() const noexcept { return _count_elems == 0; }
  Multistack& operator=(const Multistack&) = delete;

  T pop(size_t);
  void push(T, size_t);
};

template <class T>
Multistack<T>::Multistack(size_t amount, size_t size) {
  if (amount == 0 || size < amount)
    throw std::out_of_range("Impossible amount/size");
  _data = new T[size];
  _size = size;
  _amount_stacks = amount;
  _count_elems = 0;
  _L = new int[amount];
  _R = new int[amount];
  _tops = new int[amount];
  size_t onestackcapacity = size / amount;
  if (size % amount != 0) onestackcapacity = size / amount + 1;
  for (size_t i = 0; i < amount; i++) {
    _L[i] = static_cast<int>(i * onestackcapacity);
    _R[i] = static_cast<int>(i * onestackcapacity + onestackcapacity - 1);
    _tops[i] = _L[i] - 1;
  }
  _R[amount - 1] = static_cast<int>(size) - 1;
}

template <class T>
Multistack<T>::Multistack(const Multistack& other) {
  _data = new T[other._size];
  _amount_stacks = other._amount_stacks;
  _size = other._size;
  _count_elems = other._count_elems;
  for (size_t i = 0; i < _size; i++) _data[i] = other._data[i];
  _tops = new int[_amount_stacks];
  for (size_t i = 0; i < _amount_stacks; i++) _tops[i] = other._tops[i];
  _L = new int[_amount_stacks];
  for (size_t i = 0; i < _amount_stacks; i++) _L[i] = other._L[i];
  _R = new int[_amount_stacks];
  for (size_t i = 0; i < _amount_stacks; i++) _R[i] = other._R[i];
}

template <class T>
T Multistack<T>::pop(size_t stacknumber) {
  if (stacknumber == 0 || stacknumber > _amount_stacks ||
      (_L[stacknumber - 1] - 1) == _tops[stacknumber - 1])
    throw std::out_of_range("");
  T tmp = _data[_tops[stacknumber - 1]];
  _tops[stacknumber - 1]--;
  _count_elems--;
  return tmp;
}

template <class T>
void Multistack<T>::push(T val, size_t stacknumber) {
  if (stacknumber == 0 || stacknumber > _amount_stacks || is_full() ||
      _tops[stacknumber - 1] == _R[stacknumber - 1])
    throw std::out_of_range("");
  _tops[stacknumber - 1]++;
  _data[_tops[stacknumber - 1]] = val;
  _count_elems++;
}

#endif  // LIB_MULTISTACK_MULTISTACK_H_
