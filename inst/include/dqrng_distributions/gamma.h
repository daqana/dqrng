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

#ifndef DQRNG_DISTRIBUTION_GAMMA_H
#define DQRNG_DISTRIBUTION_GAMMA_H 1
#include <cstdint>
#include <stdexcept>
#include <limits>
#include <type_traits>
#include "uniform.h"
#include "exponential.h"
#include "normal.h"

/*
 * Marsaglia, George, and Wai Wan Tsang. 2000. "A Simple Method for Generating Gamma Variables."
 * ACM Transactions on Mathematical Software 26 (3): 363372. https://doi.org/10.1145/358407.358414.
 */

namespace dqrng {
namespace detail {
// Gamma for scale = 1 and shape >= 1 according to  Marsaglia and Tsang (2000)
class gamma_1_distribution {
public:
  // types
  using result_type = double;
  class param_type {
  private:
    result_type shape_{};
    result_type d_{};
    result_type c_{};
  public:
    result_type shape(void) const {return shape_;}
    result_type d(void) const {return d_;}
    result_type c(void) const {return c_;}
    param_type() = default;
    explicit param_type(result_type shape) {
      if (shape < 1.0) throw std::runtime_error("shape must be >= 1");
      shape_ = shape;
      d_ = shape - 1.0/3.0;
      c_ = 1.0/std::sqrt(9.0*d_);
    }
  };
// constructors and reset functions
private:
  param_type param_;

public:
  explicit gamma_1_distribution(result_type shape) : param_{shape} {}
  explicit gamma_1_distribution(const param_type& param) : param_{param} {}
  void reset() {}

  // generating functions
  template<class URNG>
  result_type operator()(URNG& g) {
    static_assert(std::is_same<uint64_t, typename URNG::result_type>::value,
                  "Provided RNG has wrong result_type");
    static_assert(URNG::max() == UINT64_MAX, "Provided RNG has wrong maximum.");
    static_assert(URNG::min() == 0, "Provided RNG has wrong minimum.");
    double u, v, x;
    for(;;) {
      do {
        x = detail::normal_01(g);
        v = 1.0 + param_.c() * x;
      } while (v <= 0.0);
      v = v*v*v;
      u = detail::float64full(g);
      if(u < 1.0 - 0.0331 * (x * x) * (x * x))
        return param_.d() * v;
      if(std::log(u) < 0.5 *x * x + param_.d() * (1.0 - v + std::log(v)) )
        return param_.d() * v;
      }
  }
  template<class URNG>
  result_type operator()(URNG& g, const param_type& param) {
    gamma_1_distribution dist{param};
    return dist(g);
  }

  // property functions
  param_type param() const {return param_;}
  void param(const param_type& param) {param_ = param;}
  result_type min() const {return 0.0;}
  result_type max() const {return std::numeric_limits<double>::infinity();}
  };
}


class gamma_distribution {
public:
  // types
  using result_type = double;
  class param_type {
  private:
    result_type shape_{1.}, scale_{1.};

  public:
    result_type shape(void) const {return shape_;}
    result_type scale(void) const {return scale_;}
    detail::gamma_1_distribution gamma_1{1.};

    param_type() = default;
    explicit param_type(result_type shape, result_type scale) : shape_(shape), scale_(scale) {
      if (shape <= 0.0) throw std::runtime_error("shape must be > 0");
      if (scale < 0.0) throw std::runtime_error("scale must be >= 0");

      if (shape < 1.0)
        gamma_1 = detail::gamma_1_distribution{shape + 1};
      else
        gamma_1 = detail::gamma_1_distribution{shape};
    }
  };
// constructors and reset functions
private:
  param_type param_;

public:
  explicit gamma_distribution(result_type shape, result_type scale = 1.0) : param_{shape, scale} {}
  explicit gamma_distribution(const param_type& param) : param_{param} {}
  void reset() {}

  // generating functions
  template<class URNG>
  result_type operator()(URNG& g) {
    static_assert(std::is_same<uint64_t, typename URNG::result_type>::value,
                  "Provided RNG has wrong result_type");
    static_assert(URNG::max() == UINT64_MAX, "Provided RNG has wrong maximum.");
    static_assert(URNG::min() == 0, "Provided RNG has wrong minimum.");
    if (param_.shape() == 1.0)
      return param_.scale() * detail::exponential_1(g);
    else if (param_.shape() > 1.0)
      return param_.scale() * param_.gamma_1(g);
    else // shape < 1.0
      return param_.scale() * param_.gamma_1(g) * std::pow(detail::float64full(g), 1.0 / param_.shape());
  }
  template<class URNG>
  result_type operator()(URNG& g, const param_type& param) {
    gamma_distribution dist{param};
    return dist(g);
  }

  // property functions
  param_type param() const {return param_;}
  void param(const param_type& param) {param_ = param;}
  result_type min() const {return 0.0;}
  result_type max() const {return std::numeric_limits<double>::infinity();}
};
} // namespace dqrng
#endif // DQRNG_DISTRIBUTION_GAMMA_H
