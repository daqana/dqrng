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

#ifndef DQRNG_DISTRIBUTION_FISHER_F_H
#define DQRNG_DISTRIBUTION_FISHER_F_H 1
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include "gamma.h"

/*
 * Fisher F with degrees of freedom m and n as (Gamma(m, 1) * n) / (Gamma(n, 1) * m)
 */

namespace dqrng {

class fisher_f_distribution {
public:
  // types
  using result_type = double;
  class param_type {
  private:
    result_type m_{1.};
    result_type n_{1.};

  public:
    result_type m(void) const {return m_;}
    result_type n(void) const {return n_;}

    param_type() = default;
    explicit param_type(result_type m, result_type n) : m_(m), n_(n) {
      if (m < 0.0) throw std::runtime_error("m must be >= 0");
      if (n < 0.0) throw std::runtime_error("n must be >= 0");
    }
  };
// constructors and reset functions
private:
  param_type param_;
  detail::gamma_1_distribution m_dist_;
  detail::gamma_1_distribution n_dist_;

public:
  explicit fisher_f_distribution(result_type m, result_type n) : param_(m, n),  m_dist_(m/2.), n_dist_(n/2.) {}
  explicit fisher_f_distribution(const param_type& param) : param_(param), m_dist_(param.m()/2.), n_dist_(param.n()/2.) {}
  void reset() {m_dist_.reset(); n_dist_.reset();}

  // generating functions
  template<class URNG>
  result_type operator()(URNG& g) {
    static_assert(std::is_same<uint64_t, typename URNG::result_type>::value,
                  "Provided RNG has wrong result_type");
    static_assert(URNG::max() == UINT64_MAX, "Provided RNG has wrong maximum.");
    static_assert(URNG::min() == 0, "Provided RNG has wrong minimum.");
    return (m_dist_(g) * param_.n()) / (n_dist_(g) * param_.m());
  }
  template<class URNG>
  result_type operator()(URNG& g, const param_type& param) {
    fisher_f_distribution dist{param};
    return dist(g);
  }

  // property functions
  param_type param() const {return param_;}
  void param(const param_type& param) {param_ = param;}
  result_type min() const {return 0.0;}
  result_type max() const {return std::numeric_limits<double>::infinity();}
};
} // namespace dqrng
#endif // DQRNG_DISTRIBUTION_FISHER_F_H
