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

#include <dqrng.h>
// boost headers from BH need to be available, e.g. via
// [[Rcpp::depends(BH)]]
#include <dqrng_distribution.h>

namespace dqrng {
namespace extra {
template<typename Dist, typename... Params>
double scalar_generate(Params&&... params) {
  // use global RNG from dqrng
  dqrng::random_64bit_accessor rng{};
  return rng.variate<Dist>(std::forward<Params>(params)...);
};

inline double runif(double min = 0, double max = 1) {
  if (min > max)
    Rcpp::stop("Error: 'min' must not be larger than 'max'!");
  if (min == max)
    return min;
  if(max / 2. - min / 2. > (std::numeric_limits<double>::max)() / 2.)
    return 2. * runif(min/2., max/2.);
  dqrng::random_64bit_accessor rng{};
  
  return dqrng::distribution::uniform(rng, min, max);
};

inline double rnorm(double mean = 0, double sd = 1) {
  return scalar_generate<dqrng::normal_distribution>(mean, sd);
};

inline double rexp(double rate = 1) {
  return scalar_generate<dqrng::exponential_distribution>(rate);
};
} // namespace extra
} // namespace dqrng
