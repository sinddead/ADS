#pragma once
#include <stdexcept>
class DSU {  // disjoint set union
 private:
  size_t* _parent;
  size_t _size;
  size_t* _rank;

 public:
  DSU(size_t size = 0);
  ~DSU();
  void join(size_t, size_t);
  size_t find(size_t);
};

DSU::DSU(size_t size) {
  _parent = new size_t[size];
  _rank = new size_t[size];
  _size = size;
  for (size_t i = 0; i < size; i++) {
    _parent[i] = i;
    _rank[i] = 0;
  }
}

DSU::~DSU() {
  delete[] _parent;
  delete[] _rank;
}

void DSU::join(size_t first, size_t second) {
  if (first > _size || second > _size || first == 0 || second == 0)
    throw std::out_of_range("Your number is bigger than size");
  size_t highest_rank = (_rank[first - 1] > _rank[second - 1]) ? first : second;
  size_t lowest_rank = (_rank[first - 1] < _rank[second - 1]) ? first : second;
  if (_rank[first - 1] == _rank[second - 1]) _rank[highest_rank - 1]++;
  _parent[lowest_rank - 1] = _parent[highest_rank - 1];
}

size_t DSU::find(size_t num) {
  if (num > _size || num == 0)
    throw std::out_of_range("Your number is bigger than size");
  if (_parent[num - 1] == (num - 1))
    return (num - 1);
  else {
    _parent[num - 1] = find(num);
    return _parent[num - 1];
  }
}