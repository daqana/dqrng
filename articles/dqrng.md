# Fast Pseudo Random Number Generators for R

The dqrng package provides fast random number generators (RNG) with good
statistical properties for usage with R. It combines these RNGs with
fast distribution functions to sample from uniform, normal, log-normal,
or exponential distributions. Both the RNGs and the distribution
functions are distributed as C++ header-only library.

## Supported Random Number Generators

Support for the following 64bit RNGs is currently included:

- **pcg64** The default 64 bit variant from the PCG family developed by
  Melissa O’Neill. See O’Neill (2014) and <https://www.pcg-random.org/>
  for more details.
- **Xoroshiro128++** and **Xoshiro256++** RNGs developed by David
  Blackman and Sebastiano Vigna. See Blackman and Vigna (2021) and
  <https://prng.di.unimi.it/> for more details. The older generators
  Xoroshiro128+ and Xoshiro256+ should be used only for backwards
  compatibility.
- **MWC192X** A scrambled multiply-with-carry generator developed by
  Vigna (2026). See <https://prng.di.unimi.it/> for more details.
- **Threefry** The 64 bit version of the 20 rounds Threefry engine
  (Salmon et al. 2011) as provided by the package ‘sitmo’.

Of these RNGs Xoroshiro128++ is used as default since it is fast, small
and has good statistical properties.

## Usage from R

Using these RNGs from R is deliberately similar to using R’s build-in
RNGs:

- [`dqRNGkind()`](https://daqana.github.io/dqrng/reference/dqrng-functions.md)
  is analogue to [`RNGkind()`](https://rdrr.io/r/base/Random.html) and
  sets the RNG
- [`dqset.seed()`](https://daqana.github.io/dqrng/reference/dqrng-functions.md)
  is analogue to [`set.seed()`](https://rdrr.io/r/base/Random.html) and
  sets the seed
- [`dqrunif()`](https://daqana.github.io/dqrng/reference/dqrng-functions.md),
  [`dqrnorm()`](https://daqana.github.io/dqrng/reference/dqrng-functions.md),
  [`dqrlnorm()`](https://daqana.github.io/dqrng/reference/dqrng-functions.md),
  and
  [`dqrexp()`](https://daqana.github.io/dqrng/reference/dqrng-functions.md)
  are analogue to [`runif()`](https://rdrr.io/r/stats/Uniform.html),
  [`rnorm()`](https://rdrr.io/r/stats/Normal.html),
  [`rlnorm()`](https://rdrr.io/r/stats/Lognormal.html), and
  [`rexp()`](https://rdrr.io/r/stats/Exponential.html) and sample from
  uniform, normal, lognormal, or exponential distributions
- [`dqsample()`](https://daqana.github.io/dqrng/reference/dqsample.md)
  and `dqsample.int` are analogue to `sample` and `sample.int` for
  creating random samples of vectors and vector indices

Let’s look at the classical example of calculating $`\pi`$ via
simulation. The basic idea is to generate a large number of random
points within the unit square. An approximation for $`\pi`$ can then be
calculated from the ratio of points within the unit circle to the total
number of points. A vectorized implementation in R where we can switch
the RNG might look like this:

``` r

N <- 1e7
piR <- function(n, rng = stats::runif) {
    x <- rng(n)
    y <- rng(n)
    4 * sum(sqrt(x^2 + y^2) < 1.0) / n
}
set.seed(42)
system.time(cat("pi ~= ", piR(N), "\n"))
#> pi ~=  3.140899
#>    user  system elapsed 
#>   1.798   0.220   2.027
```

Using dqrng is about three times faster:

``` r

library(dqrng)
dqset.seed(42)
system.time(cat("pi ~= ", piR(N, rng = dqrng::dqrunif), "\n"))
#> pi ~=  3.141349
#>    user  system elapsed 
#>   0.566   0.157   0.723
```

Since the calculations add a constant off-set, the speed-up for the RNGs
alone has to be even greater:

``` r

system.time(stats::runif(N))
#>    user  system elapsed 
#>   0.343   0.044   0.388
system.time(dqrng::dqrunif(N))
#>    user  system elapsed 
#>   0.076   0.048   0.125
```

Similar for the exponential distribution:

``` r

system.time(stats::rexp(N))
#>    user  system elapsed 
#>   0.504   0.050   0.556
system.time(dqrng::dqrexp(N))
#>    user  system elapsed 
#>   0.069   0.028   0.097
```

And for the (log)normal distribution:

``` r

system.time(stats::rnorm(N))
#>    user  system elapsed 
#>   0.710   0.046   0.756
system.time(dqrng::dqrnorm(N))
#>    user  system elapsed 
#>   0.061   0.042   0.103
system.time(stats::rlnorm(N))
#>    user  system elapsed 
#>   0.921   0.044   0.967
system.time(dqrng::dqrlnorm(N))
#>    user  system elapsed 
#>   0.159   0.040   0.200
```

As well as for sampling with and without replacement:

``` r

system.time(for (i in 1:100)   sample.int(N, N/100, replace = TRUE))
#>    user  system elapsed 
#>   0.729   0.015   0.783
system.time(for (i in 1:100) dqsample.int(N, N/100, replace = TRUE))
#>    user  system elapsed 
#>   0.061   0.011   0.073
system.time(for (i in 1:100)   sample.int(N, N/100))
#>    user  system elapsed 
#>   2.770   2.161   4.931
system.time(for (i in 1:100) dqsample.int(N, N/100))
#>    user  system elapsed 
#>   0.284   0.018   0.302
```

It is also possible to register the supplied generators as user-supplied
RNGs. This way [`set.seed()`](https://rdrr.io/r/base/Random.html) and
[`dqset.seed()`](https://daqana.github.io/dqrng/reference/dqrng-functions.md)
influence both `(dq)runif` and `(dq)rnorm` in the same way. This is also
true for other `r<dist>` functions, but note that `rexp` and `dqrexp`
still give different results:

``` r

register_methods()
set.seed(4711);   stats::runif(5)
#> [1] 0.3143534 0.7835753 0.1443660 0.1109871 0.6433407
set.seed(4711);   dqrng::dqrunif(5)
#> [1] 0.3143534 0.7835753 0.1443660 0.1109871 0.6433407
dqset.seed(4711); stats::rnorm(5)
#> [1]  0.6654198 -0.8923028  0.4976067  0.3005745 -1.3271454
dqset.seed(4711); dqrng::dqrnorm(5)
#> [1]  0.6654198 -0.8923028  0.4976067  0.3005745 -1.3271454
dqset.seed(4711); stats::rlnorm(5)
#> [1] 1.9453071 0.4097112 1.6447801 1.3506345 0.2652333
dqset.seed(4711); dqrng::dqrlnorm(5)
#> [1] 1.9453071 0.4097112 1.6447801 1.3506345 0.2652333
set.seed(4711);   stats::rt(5, 10)
#> [1]  0.88822324  0.46105715 -0.71982183  0.01101503  2.58380468
dqset.seed(4711); stats::rt(5, 10)
#> [1]  0.88822324  0.46105715 -0.71982183  0.01101503  2.58380468
set.seed(4711);   stats::rexp(5, 10)
#> [1] 0.0950560698 0.0567150561 0.1541222748 0.2512966671 0.0002175758
set.seed(4711);   dqrng::dqrexp(5, 10)
#> [1] 0.05629027 0.15690836 0.05865178 0.02995967 0.06641618
restore_methods()
```

You can automatically register these methods when loading this package
by setting the option `dqrng.register_methods` to `TRUE`, e.g. with
`options(dqrng.register_methods=TRUE)`.

For some workflows it is helpful to save and restore the RNG’s type and
state, similar to how `.Randome.seed` can be saved and restored. The
function pair
[`dqrng_get_state()`](https://daqana.github.io/dqrng/reference/dqrng-functions.md)
and
[`dqrng_set_state()`](https://daqana.github.io/dqrng/reference/dqrng-functions.md)
can be used for this task:

``` r

(state <- dqrng_get_state())
#> [1] "default"             "7442421893577288217" "2933090096537006399"
dqrunif(5)
#> [1] 0.850198175 0.184318214 0.003138956 0.071103977 0.430195275
# many other operations, that could even change the used RNG type
dqrng_set_state(state)
dqrunif(5)
#> [1] 0.850198175 0.184318214 0.003138956 0.071103977 0.430195275
```

Note that the state is represented by a character vector, since the
unsigned 64 and 128 bit integers used by the supported RNGs cannot be
represented in R otherwise. Generally this state should be treated as an
implementation detail and not manipulated directly.

## Usage from C++

The RNGs and distributions functions can also be used from C++ at
various levels of abstraction. Technically there are three ways to make
use of dqrng at the C++ level:

- use `// [[Rcpp::depends(dqrng)]]` together with
  [`Rcpp::sourceCpp()`](https://rdrr.io/pkg/Rcpp/man/sourceCpp.html)
- use `Rcpp::cppFunction(depends = "dqrng", ...)`
- use an R package with `LinkingTo: dqrng`

Here only the first approach is shown.

### Using the compiled library functions

The functions available in R directly call corresponding C++ functions.
These functions are also available at the C++ level if you include
`dqrng.h`. The full list of functions is available with
[`vignette("cpp-api", package = "dqrng")`](https://daqana.github.io/dqrng/articles/cpp-api.md).
Revisiting the example of approximating $`\pi`$ we can use:

``` cpp
// [[Rcpp::depends(dqrng)]]
#include <Rcpp.h>
#include <dqrng.h>

using Rcpp::IntegerVector;
using Rcpp::NumericVector;
using Rcpp::sqrt;
using Rcpp::sum;
using dqrng::dqrunif;

// [[Rcpp::export]]
double piCpp(const int n) {
  dqrng::dqset_seed(IntegerVector::create(42));
  NumericVector x = dqrunif(n);
  NumericVector y = dqrunif(n);
  NumericVector d = sqrt(x*x + y*y);
  return 4.0 * sum(d < 1.0) / n;
}
```

``` r

system.time(cat("pi ~= ", piCpp(1e7), "\n"))
#> pi ~=  3.141349
#>    user  system elapsed 
#>   0.605   0.113   0.718
```

Note that in C++ you have to use `dqrng::dqset_seed()`, whereas the
analogue function in the R interface is called
[`dqrng::dqset.seed()`](https://daqana.github.io/dqrng/reference/dqrng-functions.md).
For sampling with and without replacement `dqrng::dqsample_int()` and
`dqrng::dqsample_num()` are the analogue of
[`dqrng::dqsample.int()`](https://daqana.github.io/dqrng/reference/dqsample.md)
in the R interface:

``` cpp
// [[Rcpp::depends(dqrng)]]
#include <Rcpp.h>
#include <dqrng.h>

// [[Rcpp::export]]
void sampleCpp(const int n) {
  dqrng::dqset_seed(Rcpp::IntegerVector::create(42));
  Rcpp::IntegerVector sample = dqrng::dqsample_int(n, n/100, true);
  Rcpp::Rcout << sample << std::endl;
}
```

``` r

sampleCpp(1000)
#> 908 934 330 647 950 802 204 248 342 103
```

### Using the header only library

The RNG wrapper and distributions functions can be used from C++ by
including `dqrng_generator.h` and `dqrng_distribution.h`. Note that the
header files for the generators require C++11 or later, while the header
files for the distributions require C++17 with C++20 or later being
preferred. To be on the save side we will explicitly request C++17 in
examples where this might be necessary. Note that this is not needed for
most R installations, since C++17 is the default since R 4.3.

As an explicit example, you can use the distribution functions from
dqrng together with some foreign 64bit RNG. Here a minimal
[SplitMix](https://prng.di.unimi.it/splitmix.c) generator is used
together with `dqrng::normal_distribution`:

``` cpp
#include <Rcpp.h>
// [[Rcpp::depends(dqrng)]]
#include <dqrng_generator.h>
// request C++17 to be save; often not needed
// [[Rcpp::plugins(cpp17)]]
#include <dqrng_distribution.h>

class SplitMix {
public:
  typedef uint64_t result_type;
  SplitMix (result_type seed) : state(seed) {};
  result_type operator() () {
    result_type z = (state += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
  }
  void seed(result_type seed) {state = seed;}
  static constexpr result_type min() {return 0;};
  static constexpr result_type max() {return UINT64_MAX;};

private:
  result_type state;

public:
  friend std::ostream& operator<<(std::ostream& ost, const SplitMix& e) {
    return ost << e.state;
  }
  friend std::istream& operator>>(std::istream& ist, SplitMix& e) {
    return ist >> e.state;
  }
};

// [[Rcpp::export]]
Rcpp::NumericVector splitmix_rnorm(const int n, const double mean = 0.0, const double sd = 1.0) {
  auto rng = dqrng::generator<SplitMix>(42);
  Rcpp::NumericVector result(n);
  rng->generate<dqrng::normal_distribution>(result, mean, sd);
  return result;
}
```

``` r

splitmix_rnorm(10)
#>  [1] -0.71716518  1.02676002  1.03668729  0.95973357  0.04410489 -0.79508892  0.77545194 -0.51307647
#>  [9]  0.62463554 -0.92950052
system.time(splitmix_rnorm(1e7))
#>    user  system elapsed 
#>   0.065   0.046   0.112
```

Since SplitMix is a very fast RNG, the speed of this function is
comparable to `dqrnorm`. Generally speaking you can use any C++11
compliant RNG with 64 bit output size. For example, here the 64 bit
Threefry engine with 13 rounds from package sitmo is used:

``` cpp
#include <Rcpp.h>
// [[Rcpp::depends(dqrng, sitmo)]]
#include <dqrng_generator.h>
// request C++17 to be save; often not needed
// [[Rcpp::plugins(cpp17)]]
#include <dqrng_distribution.h>
#include <threefry.h>

// [[Rcpp::export]]
Rcpp::NumericVector threefry_rnorm(const int n, const double mean = 0.0, const double sd = 1.0) {
  auto rng = dqrng::generator<sitmo::threefry_13_64>(42);
  Rcpp::NumericVector result(n);
  rng->generate<dqrng::normal_distribution>(result, mean, sd);
  return result;
}
```

``` r

threefry_rnorm(10)
#>  [1]  0.1596638  0.8278577 -0.8418446 -2.6928457 -0.3516602 -1.4707476 -0.9927389  0.4987719
#>  [9] -0.3958559 -0.8024005
system.time(threefry_rnorm(1e7))
#>    user  system elapsed 
#>   0.177   0.038   0.215
```

Note that for the (recommended) Threefry engine with 20 rounds some
additional integration is provided in the `dqrng_threefry.h` header
file.

Alternatively, you could combine the included RNGs together with dqrng’s
tooling and some other distribution function. For example, this function
generates random numbers according to the normal distribution using the
standard library from C++11:

``` cpp
#include <random>
#include <Rcpp.h>
// [[Rcpp::depends(dqrng)]]
#include <dqrng_generator.h>
#include <xoshiro.h>

// [[Rcpp::export]]
Rcpp::NumericVector std_rnorm(const int n, const double mean = 0.0, const double sd = 1.0) {
  auto rng = dqrng::generator<dqrng::xoroshiro128plusplus>(42);
  Rcpp::NumericVector result(n);
  rng->generate<std::normal_distribution>(result, mean, sd);
  return result;
}
```

``` r

std_rnorm(10)
#>  [1] -0.26880424  0.64805041 -0.68335332 -0.26321337 -0.94099335 -0.02346213 -0.75671470 -1.04353248
#>  [9]  1.06100816  0.26056680
system.time(std_rnorm(1e7))
#>    user  system elapsed 
#>   0.233   0.040   0.274
```

Typically this is not as fast as `dqrnorm`, but the technique is useful
to support distributions not (yet) included in dqrng. Note however, that
the algorithms used for the distributions from C++11 are *implementation
defined*.

Finally you could directly use the base generators, which are provided
as header-only libraries, without dqrng’s tooling. For example, the
following function uses the 32 bit PCG variant together with Boost’s
normal distribution function:

``` cpp
#include <Rcpp.h>
// [[Rcpp::depends(dqrng, BH)]]
#include <pcg_random.hpp>
#include <boost/random/normal_distribution.hpp>

// [[Rcpp::export]]
Rcpp::NumericVector boost_pcg_rnorm(const int n, const double mean = 0.0, const double sd = 1.0) {
  pcg32 rng(42);
  boost::random::normal_distribution<double> dist(mean, sd);
  Rcpp::NumericVector result(n);
  std::generate(result.begin(), result.end(), [&dist, &rng](){return dist(rng);});
  return result;
}
```

``` r

boost_pcg_rnorm(10)
#>  [1] -0.3150422  0.1752942  0.3376786 -1.5319224 -2.8926040  0.2010261 -0.6661484  0.8822286
#>  [9] -0.3259150  0.1027345
system.time(boost_pcg_rnorm(1e7))
#>    user  system elapsed 
#>   0.096   0.042   0.139
```

This is quite fast since `boost::random::normal_distribution` uses the
fast Ziggurat algorithm (Marsaglia and Tsang 2000). For some
applications it is necessary to draw random numbers from multiple
distributions with varying parameters. The following function uses a
binomial distribution (from `boost.random`) as well as the normal
distribution from `dqrng`. The parameters of the distributions are
adjusted for every draw using `<distribution>::param_type`:

``` cpp
#include <Rcpp.h>
// [[Rcpp::depends(dqrng, BH)]]
#include <boost/random/binomial_distribution.hpp>
#include <dqrng_generator.h>
// request C++17 to be save; often not needed
// [[Rcpp::plugins(cpp17)]]
#include <dqrng_distribution.h>

// [[Rcpp::export]]
Rcpp::NumericMatrix multiple_distributions(int n) {
  auto rng = dqrng::generator<dqrng::xoshiro256plusplus>(42);
  Rcpp::NumericMatrix out(n, 3);
  double p = 0.0;
  for (int i = 0; i < n; ++i) {
    p = double(i) / double(n);
    out(i,0) = rng->variate<boost::random::binomial_distribution<int>>(1, p);
    out(i,1) = rng->variate<dqrng::normal_distribution>(p, 1.0);
    out(i,2) = rng->variate<dqrng::normal_distribution>(4.0, 3.0 - p);
  }
  Rcpp::colnames(out) = Rcpp::CharacterVector::create("Bernoulli", "Normal1", "Normal2");
  return out;
}

/*** R
*/
```

``` r

multiple_distributions(5)
#>      Bernoulli    Normal1   Normal2
#> [1,]         0  0.9017540 3.8601150
#> [2,]         0 -0.4677739 0.4284639
#> [3,]         0 -1.1484083 5.1180677
#> [4,]         0 -1.1584171 2.0178426
#> [5,]         1  0.9545029 5.9704623
```

## Accessing the global RNG

You may use the class `dqrng::random_64bit_accessor` to use the
**seeded** RNG engine of `dqrng`. Please note that the included RNG will
be invalidated if `dqRNGkind` is called. You therefore should use this
calls only within functions:

``` cpp
#include <Rcpp.h>
// [[Rcpp::depends(dqrng, BH)]]
#include <boost/random/binomial_distribution.hpp>
#include <dqrng.h>
// request C++17 to be save; often not needed
// [[Rcpp::plugins(cpp17)]]
#include <dqrng_distribution.h>

// [[Rcpp::export]]
Rcpp::NumericMatrix multiple_distributions(int n) {
  dqrng::random_64bit_accessor rng{};
  Rcpp::NumericMatrix out(n, 3);
  double p = 0.0;
  for (int i = 0; i < n; ++i) {
    p = double(i) / double(n);
    out(i,0) = rng.variate<boost::random::binomial_distribution<int>>(1, p);
    out(i,1) = rng.variate<dqrng::normal_distribution>(p, 1.0);
    out(i,2) = rng.variate<dqrng::normal_distribution>(4.0, 3.0 - p);
  }
  Rcpp::colnames(out) = Rcpp::CharacterVector::create("Bernoulli", "Normal1", "Normal2");
  return out;
}
```

``` r

dqRNGkind("Xoshiro256++")
dqset.seed(42)
multiple_distributions(5)
#>      Bernoulli    Normal1   Normal2
#> [1,]         0  0.9017540 3.8601150
#> [2,]         0 -0.4677739 0.4284639
#> [3,]         0 -1.1484083 5.1180677
#> [4,]         0 -1.1584171 2.0178426
#> [5,]         1  0.9545029 5.9704623
```

## References

Blackman, David, and Sebastiano Vigna. 2021. “Scrambled Linear
Pseudorandom Number Generators.” *ACM Transactions on Mathematical
Software* 47 (4): 1–32. <https://doi.org/10.1145/3460772>.

Marsaglia, George, and Wai Wan Tsang. 2000. “The Ziggurat Method for
Generating Random Variables.” *Journal of Statistical Software* 5 (8).
<https://doi.org/10.18637/jss.v005.i08>.

O’Neill, Melissa. 2014. *PCG: A Family of Simple Fast Space-Efficient
Statistically Good Algorithms for Random Number Generation*.
HMC-CS-2014-0905. <https://www.cs.hmc.edu/tr/hmc-cs-2014-0905.pdf>.

Salmon, John K., Mark A. Moraes, Ron O. Dror, and David E. Shaw. 2011.
“Parallel Random Numbers: As Easy As 1, 2, 3.” *Proceedings of 2011
International Conference for High Performance Computing, Networking,
Storage and Analysis* (New York, NY, USA), SC ’11, November, 16:1–12.
<https://doi.org/10.1145/2063384.2063405>.

Vigna, Sebastiano. 2026. *Scrambled Multiply-with-Carry Pseudorandom
Number Generators*. arXiv:2610.27313. arXiv.
<https://doi.org/10.48550/arXiv.2610.27313>.
