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

#include <bit>
#include <cstdint>
#include <type_traits>
#ifndef DQRNG_DISTRIBUTION_UNIFORM_H
#define DQRNG_DISTRIBUTION_UNIFORM_H 1

namespace dqrng {
namespace detail {
/*
This is Float64full() from
https://github.com/pekkizen/prng/wiki/uniFloats

Copyright (c) 2020, Pekka Pulkkinen

Copying and distribution of this article, ideas and source code are permitted
worldwide, without royalty, in any medium, provided the copyright notice is
preserved and a reference to this article is given.
*/
template<class URNG>
inline double float64full(URNG& g) {
static_assert(std::is_same<uint64_t, typename URNG::result_type>::value,
                "Provided RNG has wrong result_type");
static_assert(URNG::max() == UINT64_MAX, "Provided RNG has wrong maximum.");
static_assert(URNG::min() == 0, "Provided RNG has wrong minimum.");
  uint64_t u = g();
  uint64_t z = __builtin_clzll(u) + 1;
  if (z <= 12) {                         // 99.975% of cases
    return std::bit_cast<double>((1023 - z) << 52 | u << z >> 12);
  }
  z--;
  uint64_t exp = 0;
  while (u == 0) {
    u = g(); // # nocov start
    z = __builtin_clzll(u);
    exp += 64;
    if (exp + z >= 1074) return 0.0; // # nocov end
  }
  u = u << z | g() >> (64 - z);
  exp += z;
  if (exp < 1022) {
    return std::bit_cast<double>((1022 - exp) << 52 | u << 1 >> 12);
  }
  return std::bit_cast<double>(u >> (exp - 1022) >> 12); // # nocov 2^52 subnormal floats
}

}
class uniform_distribution {
public:
  // types
  using result_type = double;
  class param_type {
  private:
    result_type min_{0.}, max_{1.}, diff_{1.};

  public:
    result_type min(void) const {return min_;}
    result_type max(void) const {return max_;}
    result_type diff(void) const {return diff_;}

    param_type() = default;
    explicit param_type(result_type min, result_type max) : min_(min), max_(max), diff_(max - min) {}
  };
// constructors and reset functions
private:
  param_type param_;

public:
  explicit uniform_distribution(result_type min = 0.0, result_type max = 1.0) : param_{min, max} {}
  explicit uniform_distribution(const param_type& param) : param_{param} {}
  void reset() {}

  // generating functions
  template<class URNG>
  result_type operator()(URNG& g) {
    static_assert(std::is_same<uint64_t, typename URNG::result_type>::value,
                  "Provided RNG has wrong result_type");
    static_assert(URNG::max() == UINT64_MAX, "Provided RNG has wrong maximum.");
    static_assert(URNG::min() == 0, "Provided RNG has wrong minimum.");
    return param_.diff() * detail::float64full(g) + param_.min();
  }
  template<class URNG>
  result_type operator()(URNG& g, const param_type& param) {
    uniform_distribution dist{param};
    return dist(g);
  }

  // property functions
  param_type param() const {return param_;}
  void param(const param_type& param) {param_ = param;}
  result_type min() const {return param_.min();}
  result_type max() const {return param_.max();}
};

} // namespace dqrng

#endif // DQRNG_DISTRIBUTION_UNIFORM_H
