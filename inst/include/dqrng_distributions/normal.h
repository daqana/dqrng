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

#include <cmath>
#include <cstdint>
#include <limits>
#include <type_traits>
#include "ziggurat.h"
#ifndef DQRNG_DISTRIBUTION_NORMAL_H
#define DQRNG_DISTRIBUTION_NORMAL_H 1

namespace dqrng {

class normal_distribution {
public:
  // types
  using result_type = double;
  NormalizedGaussian zigg;
  class param_type {
  private:
    result_type mean_{0.}, sd_{1.};


  public:
    result_type mean(void) const {return mean_;}
    result_type sd(void) const {return sd_;}

    param_type() = default;
    explicit param_type(result_type mean, result_type sd) : mean_(mean), sd_(sd) {}
  };
// constructors and reset functions
private:
  param_type param_;

  template<class URNG>
  result_type normal01(URNG& g) {
    return zigg.sample(g);
  }

public:
  explicit normal_distribution(result_type mean = 0.0, result_type sd = 1.0) : param_{mean, sd} {}
  explicit normal_distribution(const param_type& param) : param_{param} {}
  void reset() {}

  // generating functions
  template<class URNG>
  result_type operator()(URNG& g) {
    static_assert(std::is_same<uint64_t, typename URNG::result_type>::value,
                  "Provided RNG has wrong result_type");
    static_assert(URNG::max() == UINT64_MAX, "Provided RNG has wrong maximum.");
    static_assert(URNG::min() == 0, "Provided RNG has wrong minimum.");
    return param_.sd() * normal01(g) + param_.mean();
  }
  template<class URNG>
  result_type operator()(URNG& g, const param_type& param) {
    normal_distribution dist{param};
    return dist(g);
  }

  // property functions
  param_type param() const {return param_;}
  void param(const param_type& param) {param_ = param;}
  result_type min() const {return std::numeric_limits<double>::min();}
  result_type max() const {return std::numeric_limits<double>::max();}
};
} // namespace dqrng
#endif // DQRNG_DISTRIBUTION_NORMAL_H
