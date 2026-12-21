// Copyright 2024 Roman Malakhov

#ifndef LIB_DSU_LIB_DSU_H_
#define LIB_DSU_LIB_DSU_H_

#include <cstddef>
#include <stdexcept>

class DSU {  // disjoint set union
 private:
  size_t* _parent;
  size_t _size;
  size_t* _rank;

 public:
  explicit DSU(size_t size = 0);
  ~DSU();
  void join(size_t, size_t);
  size_t find(size_t);
};

#endif  // LIB_DSU_LIB_DSU_H_
