# C++ API

The RNGs and distributions functions can also be used from C++ at
various levels of abstraction. Technically there are three ways to make
use of dqrng at the C++ level:

- use `// [[Rcpp::depends(dqrng)]]` together with
  [`Rcpp::sourceCpp()`](https://rdrr.io/pkg/Rcpp/man/sourceCpp.html)
- use `Rcpp::cppFunction(depends = "dqrng", ...)`
- use an R package with `LinkingTo: dqrng`

The following functions are available if you include `dqrng.h`. Note
that the scalar function
[`dqrng::runif`](https://rdrr.io/r/stats/Uniform.html),
[`dqrng::rnorm`](https://rdrr.io/r/stats/Normal.html), and
[`dqrng::rexp`](https://rdrr.io/r/stats/Exponential.html) have been
removed. Please use the more flexible and faster
`dqrng::random_64bit_accessor` together with `variate<Dist>()` instead.
See also the `dqrng_extra/scalar.h` header.

## Interaction with the global RNG

### Setting seed and RNG type

``` cpp
void dqrng::dqset_seed(Rcpp::IntegerVector seed,
                       Rcpp::Nullable<Rcpp::IntegerVector> stream = R_NilValue)
void dqrng::dqRNGkind(std::string kind, const std::string& normal_kind = "ignored")
```

- `seed`: seed for the RNG; length 1 or 2

- `stream`: RNG stream to use; length 1 or 2

- `kind`: string specifying the RNG, One of “pcg64”, “Xoroshiro128+”,
  “Xoroshiro128++”, “Xoshiro256+”, “Xoshiro256++”, “MWC192X” or
  “Threefry”

- `normal-kind`:

  ignored; included for compatibility with `RNGkind`

### Advancing the RNG state to a different (sub)stream

``` cpp
void dqrng::dqrng_advance_stream(Rcpp::IntegerVector stream, bool use_substream)
```

- `stream`: RNG stream to use; length 1 or 2
- `use_substream`: use substream instead of stream; not supported for
  PCG64 and Xoroshiro128+/++/\*\*

### Getting and setting the RNG state

``` cpp
std::vector<std::string> dqrng::dqrng_get_state()
void dqrng::dqrng_set_state(std::vector<std::string> state)
```

- `state`:

  a `std::vector<std::string>` as produced by
  [`dqrng_get_state()`](https://daqana.github.io/dqrng/reference/dqrng-functions.md)

### Accessing the global RNG

``` cpp
Rcpp::XPtr<dqrng::random_64bit_generator> dqrng::get_rng()
```

Direct usage of this method is **discouraged**. The preferred way of
accessing the global RNG is to instantiate
`dqrng::random_64bit_accessor` within your function. Note that you MUST
NOT delete the global RNG. Using `dqrng::random_64bit_accessor` makes
this impossible. In addition, you SHOULD NOT store a reference to the
RNG permanently, because it can be invalidated by calls to `dqRNGkind`.
Therefore, instances of `dqrng::random_64bit_accessor` SHOULD be stored
as (non-static) variables in functions.

Note that `dqrng::random_64bit_accessor` supports
[UniformRandomBitGenerator](https://en.cppreference.com/cpp/named_req/UniformRandomBitGenerator)
and can therefore be used together with any C++11 distribution function.
In addition, the following functions are supported, since they are
inherited from the abstract parent class `random_64bit_generator`:

``` cpp
// clone RNG and select a different stream
std::unique_ptr<random_64bit_generator> clone(uint64_t stream)
// uniform doubles in [0,1) and double-int-pairs
double uniform01()
std::pair<double, int> generate_double_8bit_pair()
// uniform integers in a range
uint32_t operator() (uint32_t range)
uint64_t operator() (uint64_t range)
ResultType variate<ResultType, DistTmpl>(param1, ... paramN)
generate<DistTmpl>(container, param1, ... paramN)
generate<DistTmpl>(start, end, param1, ... paramN)
Dist::result_type variate<Dist>(param1, ... paramN)
generate<Dist>(container, param1, ... paramN)
generate<Dist>(start, end, param1, ... paramN)
```

- `stream`: RNG stream to use for the cloned RNG

- `range`:

  Integers are generated in closed interval `[0, range]`

- `ResultType`:

  Expected result from the distribution template `DistTmpl`

- `DistTmpl`:

  Distribution template like `std::uniform_distribution`.
  `DistTmpl<ResultType>` defines the full distribution.

- `Dist`:

  Full distribution like `std::uniform_distribution<double>` or
  `dqrng::normal_distriubtion`.

- `param1, ... paramN`: Necessary parameters to initialize the
  distribution.

- `container`:

  A container that is to be filled with variates from the distribution
  function. Needs to support `std::begin` and `std::end`.

- `start, end`: Forward iterators pointing to start and end of a range
  to be filled with variates from the distribution function.

## Distribution functions

### Random variates with uniform distribution

``` cpp
Rcpp::NumericVector dqrng::dqrunif(size_t n, double min = 0.0, double max = 1.0)
```

- `n`: number of observations
- `min`: lower limit of the uniform distribution
- `max`: upper limit of the uniform distribution

### Random variates with normal distribution

``` cpp
Rcpp::NumericVector dqrng::dqrnorm(size_t n, double mean = 0.0, double sd = 1.0)
```

- `n`: number of observations
- `mean`: mean value of the normal distribution
- `sd`: standard deviation of the normal distribution

### Random variates with log-normal distribution

``` cpp
Rcpp::NumericVector dqrng::dqrlnorm(size_t n, double meanlog = 0.0, double sdlog = 1.0)
```

- `n`: number of observations
- `meanlog`: mean value of the distribution on the log scale
- `sdlog`: standard deviation of the distribution on the log scale

### Random variates with exponential distribution

``` cpp
Rcpp::NumericVector dqrng::dqrexp(size_t n, double rate = 1.0)
```

- `n`: number of observations
- `rate`: rate of the exponential distribution

### Random variates with Rademacher distribution

``` cpp
Rcpp::IntegerVector dqrng::dqrrademacher(size_t n)
```

- `n`: number of observations

### Random variates with gamma distribution

``` cpp
Rcpp::NumericVector dqrgamma(size_t n, double shape, double scale = 1.0)
```

- `n`: number of observations
- `shape`: shape of the gamma distribution
- `scale`: scale of the gamma distribution (inverse rate)

### Random variates with chi-squared distribution

``` cpp
Rcpp::NumericVector dqrchisq(size_t n, double df)
```

- `n`: number of observations
- `df`: degrees of freedom of the chi-squared distribution

### Random variates with beta distribution

``` cpp
Rcpp::NumericVector dqrbeta(size_t n, double shape1, double shape2)
```

- `n`: number of observations

`shape1`, `shape2` :non-negative shape parameters of the beta
distribution

### Random variates with Student t distribution

``` cpp
Rcpp::NumericVector dqrt(size_t n, double df)
```

- `n`: number of observations
- `df`: degrees of freedom of the Student t distribution

### Random variates with Fisher f distribution

``` cpp
Rcpp::NumericVector dqrf(size_t n, double df1, double df2)
```

- `n`: number of observations
- `df1`, `df2` : degrees of freedom of the Fisher f distribution

## Random sampling

``` cpp
Rcpp::IntegerVector dqrng::dqsample_int(int n, int size, bool replace = false,
                                        Rcpp::Nullable<Rcpp::NumericVector> probs = R_NilValue,
                                        int offset = 0)
Rcpp::NumericVector dqrng::dqsample_num(double n, double size, bool replace = false,
                                        Rcpp::Nullable<Rcpp::NumericVector> probs = R_NilValue,
                                        int offset = 0)
```

- `n`: a positive number, the number of items to choose from

- `size`: a non-negative number giving the number of items to choose

- `replace`: should sampling be with replacement?

- `prob`: a vector of probability weights for obtaining the elements of
  the vector being sampled

- `offset`:

  sample from range `[offset, offset + m)`

The two functions are used for “normal” and “long-vector” support in R.
