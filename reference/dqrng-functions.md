# R interface

The `dqrng` package provides several fast random number generators
together with fast functions for generating random numbers according to
several standard distributions. The functions `dqset.seed` and
`dqRNGkind` are modeled after the `base` functions
[`set.seed`](https://rdrr.io/r/base/Random.html) and
[`RNGkind`](https://rdrr.io/r/base/Random.html). The functions
`dqr<dist>` are modeled after the functions `r<dist>` from the `stats`
package. However, note that the functions provided here do not accept
vector arguments for the number of observations as well as the
parameters describing the distribution functions. Please see
[`register_methods`](https://daqana.github.io/dqrng/reference/user-supplied-rng.md)
if you need this functionality.

`dqrrademacher` uses a fast algorithm to generate random Rademacher
variables (-1 and 1 with equal probability). To do so, it generates a
random 64 bit integer and then uses each bit to generate a 0/1 variable.
This generates 64 integers per random number generation.

`dqrng_get_state` and `dqrng_set_state` can be used to get and set the
RNG's internal state. The character vector should not be manipulated
directly.

## Usage

``` r
dqRNGkind(kind, normal_kind = "ignored")

dqrng_get_state()

dqrng_set_state(state)

dqrunif(n, min = 0, max = 1)

dqrnorm(n, mean = 0, sd = 1)

dqrlnorm(n, meanlog = 0, sdlog = 1)

dqrexp(n, rate = 1)

dqrchisq(n, df)

dqrbeta(n, shape1, shape2)

dqrt(n, df)

dqrf(n, df1, df2)

dqrrademacher(n)

dqset.seed(seed, stream = NULL)

dqrng_get_saved_state()

dqrgamma(n, shape, rate = 1, scale = 1/rate)
```

## Arguments

- kind:

  string specifying the RNG (see details)

- normal_kind:

  ignored; included for compatibility with
  [`RNGkind`](https://rdrr.io/r/base/Random.html)

- state:

  character vector representation of the RNG's internal state

- n:

  number of observations

- min:

  lower limit of the uniform distribution

- max:

  upper limit of the uniform distribution

- mean:

  mean value of the normal distribution

- sd:

  standard deviation of the normal distribution

- meanlog:

  mean value of the distribution on the log scale

- sdlog:

  standard deviation of the distribution on the log scale

- rate:

  rate of the exponential or gamma distribution

- df:

  degrees of freedom of the chi-squared and the student t distribution

- shape1, shape2:

  non-negative shape parameters of the beta distribution

- df1, df2:

  degrees of freedom of the fisher f distribution

- seed:

  integer scalar to seed the random number generator, or an integer
  vector of length 2 representing a 64-bit seed. Maybe `NULL`, see
  details.

- stream:

  integer used for selecting the RNG stream; either a scalar or a vector
  of length 2

- shape:

  shape of the gamma distribution

- scale:

  another way of specifying the rate for the gamma distribution

## Value

`dqrrademacher` returns an integer vector of length `n`. The other
functions `dq<dist>` return a numeric vector of length `n`.
`dqrng_get_state` returns a character vector representation of the RNG's
internal state.

## Details

Supported RNG kinds:

- pcg64:

  The default 64 bit variant from the PCG family developed by [O'Neill
  (2014)](#reference++oneillPCGFamilySimple2014) . See
  <https://www.pcg-random.org/> for more details.

- Xoroshiro128++ and Xoshiro256++:

  RNGs developed by [Blackman and Vigna
  (2021)](#reference++blackmanScrambledLinearPseudorandom2021) . See
  <https://prng.di.unimi.it/> for more details. The older generators
  Xoroshiro128+ and Xoshiro256+ should be used only for backwards
  compatibility.

- MWC192X:

  A scrambled multiply-with-carry generator developed by [Vigna
  (2026)](#reference++vignaScrambledMultiplywithCarryPseudorandom2026) .
  Jumping ahead takes time logarithmic in the distance. See
  <https://prng.di.unimi.it/> for more details.

- Threefry:

  The 64 bit version of the 20 rounds Threefry engine ([Salmon, Moraes,
  Dror, and Shaw 2011](#reference++salmonParallelRandomNumbers2011)) as
  provided by
  [`sitmo-package`](https://rdrr.io/pkg/sitmo/man/sitmo-package.html)

Xoroshiro128++ is the default since it is fast, small and has good
statistical properties.

Supported distribution functions:

- Uniform:

  Uses [Pulkkinen
  (2020)](#reference++pulkkinenApproximatingStandardUniform2020) to
  generate any floating point number in `[0,1)` with appropriate
  probability.

- Normal, log-normal, and exponential:

  Uses the Ziggurat algorithm ([Marsaglia and Tsang
  2000](#reference++marsagliaZigguratMethodGenerating2000)) in the
  formulation of [McFarland
  (2016)](#reference++mcfarlandModifiedZigguratAlgorithm2016) .

- Gamma:

  Uses the algorithm by [Marsaglia and Tsang
  (2000)](#reference++marsagliaSimpleMethodGenerating2000) .

- Chi-squared, beta, Student t, and Fisher f:

  Use gamma and normal distribution.

- Rademacher:

  Uses an efficient algorithm where every 64bit integer returned by the
  RNG is used to define 64 values in the output.

See
[`generateSeedVectors`](https://daqana.github.io/dqrng/reference/generateSeedVectors.md)
for rapid generation of integer-vector seeds that provide 64 bits of
entropy. These allow full exploration of the state space of the 64-bit
RNGs provided in this package.

If the provided `seed` is `NULL`, a seed is generated from R's RNG
without state alteration. This happens automatically when the package is
loaded, so that the RNG is always properly seeded. Using the function
`dqrng_get_saved_state()` one can retrieve the state of the RNG right
after this initialization.

## References

Blackman D, Vigna S (2021). “Scrambled Linear Pseudorandom Number
Generators.” *ACM Transactions on Mathematical Software*, **47**(4),
1–32. ISSN 0098-3500, 1557-7295.
[doi:10.1145/3460772](https://doi.org/10.1145/3460772) . 1805.01407,
<https://dl.acm.org/doi/10.1145/3460772>.

Marsaglia G, Tsang WW (2000). “The Ziggurat Method for Generating Random
Variables.” *Journal of Statistical Software*, **5**(8). ISSN 1548-7660.
[doi:10.18637/jss.v005.i08](https://doi.org/10.18637/jss.v005.i08) .
<http://www.jstatsoft.org/v05/i08/>.

Marsaglia G, Tsang WW (2000). “A Simple Method for Generating Gamma
Variables.” *ACM Transactions on Mathematical Software*, **26**(3),
363–372. ISSN 0098-3500, 1557-7295.
[doi:10.1145/358407.358414](https://doi.org/10.1145/358407.358414) .
<https://dl.acm.org/doi/10.1145/358407.358414>.

McFarland CD (2016). “A Modified Ziggurat Algorithm for Generating
Exponentially and Normally Distributed Pseudorandom Numbers.” *Journal
of Statistical Computation and Simulation*, **86**(7), 1281–1294. ISSN
0094-9655, 1563-5163.
[doi:10.1080/00949655.2015.1060234](https://doi.org/10.1080/00949655.2015.1060234)
. <http://www.tandfonline.com/doi/full/10.1080/00949655.2015.1060234>.

O'Neill M (2014). “PCG: A Family of Simple Fast Space-Efficient
Statistically Good Algorithms for Random Number Generation.”
<https://www.cs.hmc.edu/tr/hmc-cs-2014-0905.pdf>.

Pulkkinen P (2020). “Approximating the Standard Uniform Distribution by
Floating Point Numbers.”
<https://github.com/pekkizen/prng/wiki/uniFloats>.

Salmon JK, Moraes MA, Dror RO, Shaw DE (2011). “Parallel Random Numbers:
As Easy As 1, 2, 3.” In *Proceedings of 2011 International Conference
for High Performance Computing, Networking, Storage and Analysis*,
series SC '11, 16:1–16:12. ISBN 978-1-4503-0771-0.
[doi:10.1145/2063384.2063405](https://doi.org/10.1145/2063384.2063405) .
<http://doi.acm.org/10.1145/2063384.2063405>.

Vigna S (2026). “Scrambled Multiply-with-Carry Pseudorandom Number
Generators.”
[doi:10.48550/arXiv.2610.27313](https://doi.org/10.48550/arXiv.2610.27313)
. 2610.27313, <http://arxiv.org/abs/2610.27313>.

## See also

[`set.seed`](https://rdrr.io/r/base/Random.html),
[`RNGkind`](https://rdrr.io/r/base/Random.html),
[`runif`](https://rdrr.io/r/stats/Uniform.html),
[`rnorm`](https://rdrr.io/r/stats/Normal.html),
[`rlnorm`](https://rdrr.io/r/stats/Lognormal.html),
[`rexp`](https://rdrr.io/r/stats/Exponential.html),
[`rgamma`](https://rdrr.io/r/stats/GammaDist.html),
[`rchisq`](https://rdrr.io/r/stats/Chisquare.html),
[`rbeta`](https://rdrr.io/r/stats/Beta.html),
[`rt`](https://rdrr.io/r/stats/TDist.html),
[`rf`](https://rdrr.io/r/stats/Fdist.html), and
[`Distributions`](https://rdrr.io/r/stats/Distributions.html)

## Examples

``` r
library(dqrng)

# Set custom RNG.
dqRNGkind("Xoshiro256++")

# Use an integer scalar to set a seed.
dqset.seed(42)

# Use integer scalars to set a seed and the stream.
dqset.seed(42, 123)

# Use an integer vector to set a seed.
dqset.seed(c(31311L, 24123423L))

# Use an integer vector to set a seed and a scalar to select the stream.
dqset.seed(c(31311L, 24123423L), 123)

# Random sampling from distributions.
dqrunif(5, min = 2, max = 10)
#> [1] 6.671009 6.819399 5.809120 7.420207 9.432123
dqrexp(5, rate = 4)
#> [1] 0.5724301 0.1676191 0.2009425 0.1199538 0.2688319
dqrnorm(5, mean = 5, sd = 3)
#> [1] 4.1872395 0.8509437 8.0181682 4.3210897 6.2013634

# get and restore the state
(state <- dqrng_get_state())
#> [1] "xoshiro256++"         "9418222475388072763"  "14697922287555972744"
#> [4] "17803728035708903246" "3873340903374287490" 
dqrunif(5)
#> [1] 0.7461946 0.3834459 0.5778508 0.3488599 0.4695689
dqrng_set_state(state)
dqrunif(5)
#> [1] 0.7461946 0.3834459 0.5778508 0.3488599 0.4695689
```
