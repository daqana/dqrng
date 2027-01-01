// Copyright 2019 Ralf Stubner (daqana GmbH)
// Copyright 2026 Ralf Stubner
//
// This file is part of dqrng.
//
// dqrng is free software: you can redistribute it and/or modify it
// under the terms of the GNU Affero General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// dqrng is distributed in the hope that it will be useful, but
// WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Affero General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with dqrng.  If not, see <http://www.gnu.org/licenses/>.

#ifndef MINIMAL_INT_SET_H
#define MINIMAL_INT_SET_H 1

#include <climits>
#include <cmath>
#include <cstdint>
#include <cstddef>
#include <stdexcept>

// Two set implementations meant to store n integers out of m possible values.
// Common interface:
// * ctor (m, n)
// * bool insert(entry)
//   returns true if insert successful and and false if entry is already in the set

namespace dqrng {
template<typename T = uint32_t>
class minimal_hash_set {
private:
  // open addressing
  T* entries;
  T empty = -1;
  std::size_t total;
  std::size_t mask;
  std::size_t size{0};

  // identity hash
  std::size_t hash(T entry) {return entry & mask;}
  // quadratic probing
  std::size_t probe(T entry, std::size_t step) {return (step * step + step)/2;}

  minimal_hash_set(std::size_t n) {
    // total will be between 1.5 * n and 3 * n
    total = 1 << static_cast<int>(std::ceil(std::log2(1.5 * n)));
    mask = total - 1;
    entries = new T[total];
    for (std::size_t i = 0; i < total; ++i)
      entries[i] = empty;
  };

public:
  minimal_hash_set(std::size_t m, std::size_t n) : minimal_hash_set(n) {};

  ~minimal_hash_set() {delete[] entries;}

  bool insert(T entry) {
    if (size > 0.8 * total)
      throw std::runtime_error("Hash set is (almost) full!"); // # nocov

    std::size_t home;
    std::size_t pos = home = hash(entry);
    for (std::size_t step = 1; empty != entries[pos]; ++step) {
      if (entry == entries[pos])
        return false; // # nocov
      pos = (home + probe(entry, step)) & mask;
    }
    entries[pos] = entry;
    ++size;
    return true;
  }
};

template<typename T = unsigned int>
class minimal_bit_set {
private:
  T* entries;
  T word_size = CHAR_BIT * sizeof(T);
  T empty = 0;

  minimal_bit_set(std::size_t m) {
    std::size_t word_count = 1 + (m - 1) / word_size;
    entries = new T[word_count];
    for (std::size_t i; i < word_count; ++i)
      entries[i] = empty;
  };

public:
  minimal_bit_set(std::size_t m, std::size_t n) : minimal_bit_set(m) {};

  ~minimal_bit_set() {delete[] entries;};

  bool insert(std::size_t entry) {
    std::size_t idx = entry / word_size;
    T bitpattern = 1 << (entry % word_size);

    if (entries[idx] & bitpattern)
      return false;

    entries[idx] |= bitpattern;
    return true;
  };
};
}
#endif // MINIMAL_INT_SET_H
