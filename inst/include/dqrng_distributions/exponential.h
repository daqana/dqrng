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

#ifndef DQRNG_DISTRIBUTION_EXPONENTIAL_H
#define DQRNG_DISTRIBUTION_EXPONENTIAL_H 1
#include <cstdint>
#include <limits>
#include <type_traits>
#include "ziggurat.h"

namespace dqrng {
namespace detail {
template<class URNG>
inline double exponential_1(URNG& g) {
static_assert(std::is_same<uint64_t, typename URNG::result_type>::value,
                "Provided RNG has wrong result_type");
static_assert(URNG::max() == UINT64_MAX, "Provided RNG has wrong maximum.");
static_assert(URNG::min() == 0, "Provided RNG has wrong minimum.");
  static Exponential zigg;
    return zigg.sample(g);
}
} // namespace detail

class exponential_distribution {
public:
  // types
  using result_type = double;
  class param_type {
  private:
    result_type rate_{1.}, mu_{1.};

  public:
    result_type rate(void) const {return rate_;}
    result_type mu(void) const {return mu_;}

    param_type() = default;
    explicit param_type(result_type rate) : rate_(rate), mu_(1/rate) {}
  };
// constructors and reset functions
private:
  param_type param_;

public:
  explicit exponential_distribution(result_type rate = 1.0) : param_{rate} {}
  explicit exponential_distribution(const param_type& param) : param_{param} {}
  void reset() {}

  // generating functions
  template<class URNG>
  result_type operator()(URNG& g) {
    static_assert(std::is_same<uint64_t, typename URNG::result_type>::value,
                  "Provided RNG has wrong result_type");
    static_assert(URNG::max() == UINT64_MAX, "Provided RNG has wrong maximum.");
    static_assert(URNG::min() == 0, "Provided RNG has wrong minimum.");
    return param_.mu() * detail::exponential_1(g);
  }
  template<class URNG>
  result_type operator()(URNG& g, const param_type& param) {
    exponential_distribution dist{param};
    return dist(g);
  }

  // property functions
  param_type param() const {return param_;}
  void param(const param_type& param) {param_ = param;}
  result_type min() const {return 0.0;}
  result_type max() const {return std::numeric_limits<double>::infinity();}
};
} // namespace dqrng
#endif // DQRNG_DISTRIBUTION_EXPONENTIAL_H
