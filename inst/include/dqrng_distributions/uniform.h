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

#include <cstdint>
#include <type_traits>
#ifndef DQRNG_DISTRIBUTION_UNIFORM_H
#define DQRNG_DISTRIBUTION_UNIFORM_H 1

namespace dqrng {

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
  template<class URNG>
  result_type uniform01(URNG& g) {
    return (g() >> 11) * 0x1.0p-53;
  }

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
    return param_.diff() * uniform01(g) + param_.min();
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
