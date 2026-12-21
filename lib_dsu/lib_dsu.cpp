// Copyright 2024 Roman Malakhov

#include "../lib_dsu/lib_dsu.h"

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
  size_t first_root = find(first);
  size_t second_root = find(second);

  if (first_root == second_root) return;

  if (_rank[first_root] < _rank[second_root]) {
    _parent[first_root] = second_root;
  } else if (_rank[first_root] > _rank[second_root]) {
    _parent[second_root] = first_root;
  } else {
    _parent[second_root] = first_root;
    _rank[first_root]++;
  }
}

size_t DSU::find(size_t num) {
  if (num > _size || num == 0)
    throw std::out_of_range("Your number is bigger than size");
  if (_parent[num - 1] == (num - 1)) {
    return (num - 1);
  } else {
    _parent[num - 1] = find(_parent[num - 1] + 1);
    return _parent[num - 1];
  }
}
