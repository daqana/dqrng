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

#ifndef DQRNG_DISTRIBUTION_CHI_SQUARED_H
#define DQRNG_DISTRIBUTION_CHI_SQUARED_H 1
#include <cstdint>
#include <stdexcept>
#include <limits>
#include <type_traits>
#include "gamma.h"

/*
 * Chi^2 with n degrees of freedom is the same as Gamma with shape n/2 and scale 2
 */

namespace dqrng {

class chi_squared_distribution {
public:
  // types
  using result_type = double;
  class param_type {
  private:
    result_type n_{1.};

  public:
    result_type n(void) const {return n_;}

    param_type() = default;
    explicit param_type(result_type n) : n_(n) {
      if (n < 0.0) throw std::runtime_error("n must be >= 0");
    }
  };
// constructors and reset functions
private:
  param_type param_;
  gamma_distribution gamma_;

public:
  explicit chi_squared_distribution(result_type n) : param_{n},  gamma_{n/2., 2.} {}
  explicit chi_squared_distribution(const param_type& param) : param_{param},  gamma_{param.n()/2., 2.} {}
  void reset() {gamma_.reset();}

  // generating functions
  template<class URNG>
  result_type operator()(URNG& g) {
    static_assert(std::is_same<uint64_t, typename URNG::result_type>::value,
                  "Provided RNG has wrong result_type");
    static_assert(URNG::max() == UINT64_MAX, "Provided RNG has wrong maximum.");
    static_assert(URNG::min() == 0, "Provided RNG has wrong minimum.");
    return gamma_(g);
  }
  template<class URNG>
  result_type operator()(URNG& g, const param_type& param) {
    chi_squared_distribution dist{param};
    return dist(g);
  }

  // property functions
  param_type param() const {return param_;}
  void param(const param_type& param) {param_ = param;}
  result_type min() const {return 0.0;}
  result_type max() const {return std::numeric_limits<double>::infinity();}
};
} // namespace dqrng
#endif // DQRNG_DISTRIBUTION_CHI_SQUARED_H
