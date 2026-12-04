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

#include "dqrng_types.h"

#ifndef DQRNG_DISTRIBUTION_UNIFORM_H
#define DQRNG_DISTRIBUTION_UNIFORM_H 1

namespace dqrng {
namespace distribution {
template<typename VEC>
inline VEC uniform(dqrng::random_64bit_generator &rng, VEC result, double min = 0., double max = 1.) {
  std::generate(result.begin(), result.end(),
                [&rng, min, max] () {return min + rng.uniform01() * (max - min);});
  return result;
}

inline double uniform(dqrng::random_64bit_generator &rng, double min = 0., double max = 1.) {
  return min + rng.uniform01() * (max - min);
}


} // namespace distribution
} // namespace dqrng


#endif // DQRNG_DISTRIBUTION_H
