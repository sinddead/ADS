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
  ~Multistack() { delete[] _data; }
  inline bool is_full() const noexcept {
    return _count_elems == _size;
    ;
  }
  inline bool is_empty() const noexcept { return _count_elems == 0; }
  // inline T show_last() const noexcept { return _data[_top]; }

  T pop(size_t);
  void push(T, size_t);
};

template <class T>
Multistack<T>::Multistack(size_t amount, size_t size) {
  _data = new T[size];
  _size = size;
  _amount_stacks = amount;
  _count_elems = 0;
  _L = new int[amount];
  _R = new int[amount];
  _tops = new int[amount];
  size_t counter = 0, tmpi = 0, onestackcapacity = size / amount;
  if (size % amount != 0) onestackcapacity = size / amount + 1;
  for (size_t i = 0; i < amount; i++) {
    _L[i] = counter * onestackcapacity;
    _R[i] = counter * onestackcapacity + onestackcapacity - 1;
    _tops[i] = counter * onestackcapacity - 1;
    counter++;
  }
  _R[counter] = size - 1;
}

template <class T>
Multistack<T>::Multistack(const Multistack& other) {
  _data = new T[other._size];
  _amount_stacks = other._amount_stacks;
  _size = other._size;
  _count_elems = other._count_elems;
  for (size_t i = 0; i < _size; i++) _data[i] = other._data[i];
  _tops = new T[other._tops];
  for (size_t i = 0; i < _amount_stacks; i++) _tops[i] = other._tops[i];
  _L = new T[other._L];
  for (size_t i = 0; i < _amount_stacks; i++) _L[i] = other._L[i];
  _R = new T[other._R];
  for (size_t i = 0; i < _amount_stacks; i++) _R[i] = other._R[i];
}

template <class T>
T Multistack<T>::pop(size_t stacknumber) {
  if ((_L[stacknumber - 1] - 1) == tops[stacknumber - 1] ||
      stacknumber > _amount_stacks)
    throw std::out_of_range("");
  T tmp = _data[_tops[stacknumber - 1]];
  _tops[stacknumber - 1]--;
  return tmp;
}

template <class T>
void Multistack<T>::push(T val, size_t stacknumber) {
  if (is_full() || stacknumber > _amount_stacks) throw std::out_of_range("");
  _tops[stacknumber - 1]++;
  _data[_tops[stacknumber - 1]] = val;
}
