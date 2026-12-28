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

#ifndef DQRNG_DISTRIBUTION_BETA_H
#define DQRNG_DISTRIBUTION_BETA_H 1
#include <cstdint>
#include <stdexcept>
#include <limits>
#include <type_traits>
#include "gamma.h"

/*
 * Beta with shapes alpha and beta is the same as Gamma(alpha, 1) / (Gamma(alpha, 1) + Gamma(beta, 1))
 */

namespace dqrng {

class beta_distribution {
public:
  // types
  using result_type = double;
  class param_type {
  private:
    result_type alpha_{1.};
    result_type beta_{1.};

  public:
    result_type alpha(void) const {return alpha_;}
    result_type beta(void) const {return beta_;}

    param_type() = default;
    explicit param_type(result_type alpha, result_type beta) : alpha_(alpha), beta_(beta) {
      if (alpha < 0.0) throw std::runtime_error("alpha must be >= 0");
      if (beta < 0.0) throw std::runtime_error("beta must be >= 0");
    }
  };
// constructors and reset functions
private:
  param_type param_;
  detail::gamma_1_distribution alpha_dist_;
  detail::gamma_1_distribution beta_dist_;

public:
  explicit beta_distribution(result_type alpha, result_type beta) : param_(alpha, beta),  alpha_dist_(alpha), beta_dist_(beta) {}
  explicit beta_distribution(const param_type& param) : param_(param), alpha_dist_(param.alpha()), beta_dist_(param.beta()) {}
  void reset() {alpha_dist_.reset(); beta_dist_.reset();}

  // generating functions
  template<class URNG>
  result_type operator()(URNG& g) {
    static_assert(std::is_same<uint64_t, typename URNG::result_type>::value,
                  "Provided RNG has wrong result_type");
    static_assert(URNG::max() == UINT64_MAX, "Provided RNG has wrong maximum.");
    static_assert(URNG::min() == 0, "Provided RNG has wrong minimum.");
    double Ga = alpha_dist_(g);
    double Gb = beta_dist_(g);
    return Ga / (Ga + Gb);
  }
  template<class URNG>
  result_type operator()(URNG& g, const param_type& param) {
    beta_distribution dist{param};
    return dist(g);
  }

  // property functions
  param_type param() const {return param_;}
  void param(const param_type& param) {param_ = param;}
  result_type min() const {return 0.0;}
  result_type max() const {return std::numeric_limits<double>::infinity();}
};
} // namespace dqrng
#endif // DQRNG_DISTRIBUTION_BETA_H
