# Parallel RNG usage

## Overview

When you want to use random number generators (RNG) for parallel
computations, you need to make sure that the sequences of random numbers
used by the different processes do not overlap. There are two main
approaches to this problem:[^1]

- Partition the complete sequence of random numbers produced for one
  seed into non-overlapping sequences and assign each process one
  sub-sequence.
- Re-parametrize the generator to produce independent sequences for the
  same seed.

The RNGs included in `dqrng` offer at least one of these methods for
parallel RNG usage. The precise details depend on the kind of usage of
the provided RNGs as numerated in
[`vignette("dqrng", package = "dqrng")`](https://daqana.github.io/dqrng/articles/dqrng.md).
Here we will go through them in reverse order, starting with the RNGs as
implemented in C++, followed by the provided C++ header only library and
the compiled C++ API and ending with the interface at the R level.

### C++ classes

#### Xoroshiro128+/++/\*\*, Xoshiro256+/++/\*\*, and MWC192X

The Xoroshiro128+/++/\*\* generators have a period of $`2^{128} -1`$ and
offers $`2^{64}`$ sub-sequences that are $`2^{64}`$ random draws apart
as well as $`2^{32}`$ streams that are $`2^{98}`$ random draws apart.
The Xoshiro256+/++/\*\* generators have a period of $`2^{256} -1`$ and
offers $`2^{128}`$ sub-sequences that are $`2^{128}`$ random draws apart
as well as $`2^{64}`$ streams that are $`2^{192}`$ random draws apart.
The MWC192X generator has a period of about $`2^{191}`$ and offers
$`2^{95}`$ sub-sequences that are $`2^{96}`$ random draws apart as well
as $`2^{47}`$ streams that are $`2^{144}`$ random draws apart. You can
go from one sub-sequence to the next using the `jump()` or `long_jump()`
method and the convenience wrapper `jump(int n)` or `long_jump(int n)`,
which advances to the `n`th sub-sequence; for MWC192X, they take time
logarithmic in `n`.

#### PCG64

From the PCG family we will look at pcg64, a 64-bit generator with a
period of $`2^{128}`$. It offers the function
[`advance(int n)`](https://www.pcg-random.org/using-pcg-cpp.html#void-advance-state-type-delta),
which is equivalent to `n` random draws but scales as $`O(ln(n))`$
instead of $`O(n)`$. In addition, it offers $`2^{127}`$ separate streams
that can be enabled via the function
[`set_stream(int n)`](https://www.pcg-random.org/using-pcg-cpp.html#void-pcg32-set-stream-state-type-stream)
or the [two argument
constructor](https://www.pcg-random.org/using-pcg-cpp.html#pcg32-pcg32-constructor)
with `seed` and `stream`.

#### Threefry

The generators from the Threefry family are special in two ways. First,
they are not included in `dqrng` but are instead linked from `sitmo`.
Second, it does not provide an explicit interface for accessing
different streams. Instead, the Threefry engine uses internally a
counter with $`2^{256}`$ possible states, which can be split into
different streams via the `set_counter()` method.

### C++ header only library

When including the `dqrng_generator.h` header, one gets
`dqrng::random_64bit_wrapper` class, which implements the abstract
`dqrng::random_64bit_generator`. Within this class there are multiple
places where one can set the stream of the generator:

- When creating an instance of the generator via a constructor or a
  factory method one can use the two argument version with `seed` and
  `stream`.
- When re-seeding an existing instance via the `seed(seed, stream)`
  method.
- When creating a copy of the generator that has been changed to a
  different stream via clone(stream).
- When changing an existing generator to a different stream via
  `advance_stream(int n, false)`.

The meaning of `stream` in this context depends on the used generator:

- For Xoroshiro128+/++/\*\* it corresponds to `jump(n)`, i.e. $`2^{64}`$
  sub-sequences that are $`2^{64}`$ random draws apart.
- For Xoshiro256+/++/\*\* it corresponds to `long_jump(n)`,
  i.e. $`2^{64}`$ sub-sequences that are $`2^{192}`$ random draws apart.
- For MCW192X it corresponds to `long_jump(n)`, i.e. $`2^{47}`$
  sub-sequences that are $`2^{144}`$ random draws apart.
- For PGCG64 it corresponds to one of th $`2^{127}`$ different random
  streams. Note that the logic has been changed compared with the
  original `set_stream()` from the PCG library, where the function
  argument is interpreted absolutely, i.e. `stream = 1` is always the
  same stream. In contrast, here the stream is interpreted relative to
  the current stream, so that `clone(stream = 0)` returns an exact clone
  and `advance_stream(stream = 1)` always returns the “next” stream.
  Since the first draw from “nearby” streams are related, the first draw
  from the generator is ignored. As a consequence, `advance_stream` is
  not “additive” for PCG64.
- For Threefry setting/advancing the stream simply sets/advances the
  highest of the 4 integers defining the state. This is equivalent to
  $`2^{64}`$ streams that are $`2^{192}`$ random draws apart.

Some of the generators also support the concept of a substream via
`advance_stream(int n, true)`:

- For Xoshiro256+/++/\*\* it corresponds to `jump(n)`, i.e. $`2^{128}`$
  sub-sequences that are $`2^{128}`$ random draws apart.
- For MCW192X it corresponds to `jump(n)`, i.e. $`2^{95}`$ sub-sequences
  that are $`2^{96}`$ random draws apart.
- For Threefry setting/advancing the stream simply sets/advances the
  second highest of the 4 integers defining the state. This is
  equivalent to $`2^{128}`$ streams that are $`2^{128}`$ draws apart.

Notes:

- Since `stream` is represented by an unsigned 64 bit integer, not all
  of these streams and substreams can be accessed right away.
  Consecutive calls to `advance_stream(n, use_substream)` are necessary.
- The number of available substreams is reduced when they are used to
  further division streams. In particular, Xoshiro256+/++/\*\* and
  Threefry offer $`2^{64}`$ substreams with one stream; MCW192X offers
  $`2^{48}`$.

### Compiled C++ library

The full API available from the `dqrng.h` header is documented in
[`vignette("cpp-api", package = "dqrng")`](https://daqana.github.io/dqrng/articles/cpp-api.md).
The functions relevant for parallel usage are
`dqrng::dqset_seed(seed, stream)`,
`dqrng::dqrng_advance_stream(stream, use_substream)`. All of them act on
the global RNG, that is created when the `dqrng` package is loaded. Most
of the time it makes more sense to manipulate this generator from R,
which will be discussed in the next section.

### R interface

The main functions relevant for parallel usage are
`dqset.seed(seed, stream)` and
`dqrng_advance_stream(stream, use_substream)`. All of them act on the
global RNG, that is created when the `dqrng` package is loaded.

Besides these low level functions there is also
[`dqclusterSetRNGStream()`](https://daqana.github.io/dqrng/reference/parallel.md),
which is modeled after
[`parallel::clusterSetRNGStream()`](https://rdrr.io/r/parallel/RngStream.html),
to set-up the RNGs in a `parallel`-type cluster, but deviates in some
important points.

- The only RNG provided by R that supports parallel streams is
  “L’Ecuyer-CMRG”, which is therefore enforced by the method from the
  `parallel` package. Since all RNGs from `dqrng` support this, we
  simply use the currently used RNG also on the cluster node.
- The method from `parallel` either expects a numeric seed or derives
  one from the current RNG. This is then used to create a series of
  seeds, which are then forwarded to the nodes. Our method copies the
  state from the main node to all compute nodes and advances them by 0
  to N-1 streams. The main node is advanced N streams.
- Instead of using streams one can also use substreams with
  `use_substreams = TRUE`, assuming the currently used RNG supports them
  (see above).
- By default
  [`dqclusterSetRNGStream()`](https://daqana.github.io/dqrng/reference/parallel.md)
  registers the RNG as `user-supplied` RNG on the worker nodes. This
  makes sure that any other RNG usage is also reproducible.

## Threefry: usage from R

In the following example a random matrix with 8 columns is generated in
parallel using a 2 node `parallel`-type cluster. The crucial work of
setting up the RNG streams in the cluster is done by
[`dqclusterSetRNGStream()`](https://daqana.github.io/dqrng/reference/parallel.md).
The RNG in the main process is also advanced beyond the range reserved
for the individual nodes, making it save to use afterwards. The
resulting correlation matrix should be close to the identity matrix if
the different streams are independent:

``` r

dqRNGkind("Threefry")
cl <- parallel::makeCluster(2)
dqclusterSetRNGStream(cl)
res <- parallel::clusterApply(cl, rep(1e6, 8), dqrng::dqrnorm)
parallel::stopCluster(cl)
res <- matrix(unlist(res), ncol = 8)
symnum(x = cor(res), cutpoints = c(0.001, 0.003, 0.999),
       symbols = c(" ", "?", "!", "1"),
       abbr.colnames = FALSE, corr = TRUE)
#>                     
#> [1,] 1              
#> [2,] ? 1            
#> [3,]     1          
#> [4,]   ?   1        
#> [5,]       ? 1      
#> [6,]   ? ?     1    
#> [7,]             1  
#> [8,]       ?       1
#> attr(,"legend")
#> [1] 0 ' ' 0.001 '?' 0.003 '!' 0.999 '1' 1
```

As expected the correlation matrix for the different columns is almost
equal to the identity matrix.

## Xoshiro: jump ahead with OpenMP

As an example using C++ we draw and sum a large number of uniformly
distributed numbers. This is done several times sequentially as well as
using OpenMP for parallelisation. Care has been taken to keep the global
RNG `rng` usable outside of the parallel block.

``` cpp
#include <Rcpp.h>
// [[Rcpp::depends(dqrng)]]
#include <dqrng_generator.h>
// [[Rcpp::plugins(cpp17)]]
#include <dqrng_distribution.h>
// [[Rcpp::plugins(openmp)]]
#include <omp.h>

// [[Rcpp::export]]
std::vector<double> random_sum(int n, int m) {
  dqrng::uniform_distribution dist(0.0, 1.0);               // Uniform distribution [0,1)
  auto rng = dqrng::generator<dqrng::xoshiro256plusplus>(); // seeded from R's RNG
  std::vector<double> res(m);
  for (int i = 0; i < m; ++i) {
    double lres(0);
    for (int j = 0; j < n; ++j) {
      lres += dist(*rng);
    }
    res[i] = lres / n;
  }
  return res;
}

// [[Rcpp::export]]
std::vector<double> parallel_random_sum(int n, int m, int ncores) {
  dqrng::uniform_distribution dist(0.0, 1.0);               // Uniform distribution [0,1)
  auto rng = dqrng::generator<dqrng::xoshiro256plusplus>(); // seeded from R's RNG
  std::vector<double> res(m);
  // ok to use rng here

  #pragma omp parallel num_threads(ncores)
  {
    // make thread local copy of rng and advance it by 0 ... ncores-1 jumps
    auto lrng = rng->clone(omp_get_thread_num());

    #pragma omp for
    for (int i = 0; i < m; ++i) {
      double lres(0);
      for (int j = 0; j < n; ++j) {
        lres += dist(*lrng);
      }
      res[i] = lres / n;
    }
  }
  // advance rng beyond the range reserved for parallel processing
  rng->advance_stream(ncores);
  // ok to use rng here
  return res;
}
```

``` r

bm <- bench::mark(
  parallel_random_sum(1e7, 8, 4),
  random_sum(1e7, 8),
  check = FALSE
)
bm[,1:4]
#> # A tibble: 2 × 4
#>   expression                            min   median `itr/sec`
#>   <bch:expr>                       <bch:tm> <bch:tm>     <dbl>
#> 1 parallel_random_sum(1e+07, 8, 4)    267ms    268ms      3.74
#> 2 random_sum(1e+07, 8)                565ms    565ms      1.77
```

Note that the thread local RNG uses `std::unique_ptr` instead of
`Rcpp::Xptr` since it is used in parallel code.

## PCG: multiple streams with RcppParallel

In the following example a matrix with random numbers is generated in
parallel using RcppParallel. Instead of using the more traditional
approach of generating the random numbers from a certain distribution,
we are using the fast sampling methods from `dqrng_sample.h`. The
resulting correlation matrix should be close to the identity matrix if
the different streams are independent:

``` cpp
#include <Rcpp.h>
// [[Rcpp::depends(dqrng)]]
#include <dqrng_generator.h>
#include <dqrng_sample.h>
// [[Rcpp::depends(RcppParallel)]]
#include <RcppParallel.h>

struct RandomFill : public RcppParallel::Worker {
  RcppParallel::RMatrix<int> output;
  uint64_t seed;

  RandomFill(Rcpp::IntegerMatrix output, const uint64_t seed) : output(output), seed(seed) {};

  void operator()(std::size_t begin, std::size_t end) {
    auto rng = dqrng::generator<pcg64>(seed, end);
    for (std::size_t col = begin; col < end; ++col) {
      auto sampled = dqrng::sample::sample<std::vector<int>, uint32_t>(*rng, 100000, output.nrow(), true);
      RcppParallel::RMatrix<int>::Column column = output.column(col);
      std::copy(sampled.begin(), sampled.end(), column.begin());
    }
  }
};

// [[Rcpp::export]]
Rcpp::IntegerMatrix parallel_random_matrix(const int n, const int m, const int ncores) {
  Rcpp::IntegerMatrix res(n, m);
  RandomFill randomFill(res, 42);
  RcppParallel::parallelFor(0, m, randomFill, m/ncores + 1);
  return res;
}
```

``` r

res <- parallel_random_matrix(1e6, 8, 4)
head(res)
#>       [,1]  [,2]  [,3]  [,4]  [,5]  [,6]  [,7]  [,8]
#> [1,] 67984 16279 69262  7126 21441 37720 51107 51045
#> [2,] 69310 21713 82885 81157 54051  5261 91165 17833
#> [3,] 76742 31232 78953  4626 94939 29416 85652 78296
#> [4,] 76349 47427  1770 37957 33888 59134 94591 65793
#> [5,] 85008 89224 43493  7925 60866  2464 14080 10763
#> [6,] 38017 88509 51195 73086  1883 68193 75259 62216
symnum(x = cor(res), cutpoints = c(0.001, 0.003, 0.999),
       symbols = c(" ", "?", "!", "1"),
       abbr.colnames = FALSE, corr = TRUE)
#>                     
#> [1,] 1              
#> [2,]   1            
#> [3,]   ? 1          
#> [4,]     ? 1        
#> [5,]         1      
#> [6,] ? ?     ? 1    
#> [7,]     ?       1  
#> [8,]     ?         1
#> attr(,"legend")
#> [1] 0 ' ' 0.001 '?' 0.003 '!' 0.999 '1' 1
```

So as expected the correlation matrix is almost equal to the identity
matrix.

## Using the global RNG

So far we have used our own RNG and either seeded it from R’s RNG or
with an explicit seed. As an alternative, we can also make use of
dqrng’s global RNG. This is exemplified in the template function
`parallel_generate<>()` defined in the header file
`dqrng_extra/parallel_generate.h`. A simple way to use this template
would be the following functions which generate random variates
according to the uniform, normal, or exponential distribution:

``` cpp
#include <Rcpp.h>
// [[Rcpp::depends(dqrng, RcppParallel)]]
// [[Rcpp::plugins(openmp)]]
#include <dqrng_extra/parallel_generate.h>
// [[Rcpp::plugins(cpp17)]]
#include <dqrng_distribution.h>
using dqrng::extra::parallel_generate;

// [[Rcpp::export]]
Rcpp::NumericVector runif_para(std::size_t n, double min = 0, double max = 1, bool use_substream = false,
                               std::size_t threads = 2, std::size_t streams = 24) {
  return parallel_generate<dqrng::uniform_distribution>(n, threads, streams, use_substream, min, max);
}

// [[Rcpp::export]]
Rcpp::NumericVector rnorm_para(std::size_t n, double mean = 0, double sd = 1, bool use_substream = false,
                               std::size_t threads = 2, std::size_t streams = 24) {
  return parallel_generate<dqrng::normal_distribution>(n, threads, streams, use_substream, mean, sd);
}

// [[Rcpp::export]]
Rcpp::NumericVector rexp_para(std::size_t n, double rate = 1, bool use_substream = false,
                              std::size_t threads = 2, std::size_t streams = 24) {
  return parallel_generate<dqrng::exponential_distribution>(n, threads, streams, use_substream, rate);
}
```

Generating `n` numbers is split into (about) equal `streams` streams
that are processed by `threads` threads. For an efficient distribution
of the workload it is important that `streams` is a multiple of
`threads`, since then every thread gets to process the same number of
streams. The default `streams = 24` can be used together with 1, 2, 3,
4, 6, 8, 12, and 24 threads. The result for a *given number of streams*
is *independent of the number of threads*:

``` r

dqRNGkind("default")
dqset.seed(42); norm1 <- rnorm_para(22, threads = 1)
dqset.seed(42); norm2 <- rnorm_para(22, threads = 4)
identical(norm1, norm2)
#> [1] TRUE
```

At the same time, the serial version is almost as fast as using the
normal `dqrng::dqr<dist>` function and therefore much faster than the
`stats::r<dist>` function. Using multiple threads gives a clear speed
up.

``` r

n <- 1e6
bench::mark(stats::runif(n),
            dqrng::dqrunif(n),
            runif_para(n, threads = 2L),
            runif_para(n, threads = 1L),
            check = FALSE)[, 1:6]
#> # A tibble: 4 × 6
#>   expression                       min   median `itr/sec` mem_alloc `gc/sec`
#>   <bch:expr>                  <bch:tm> <bch:tm>     <dbl> <bch:byt>    <dbl>
#> 1 stats::runif(n)               33.7ms  35.36ms      27.2    7.63MB     2.10
#> 2 dqrng::dqrunif(n)              4.5ms   9.08ms     119.     7.63MB     4.27
#> 3 runif_para(n, threads = 2L)   2.64ms   5.31ms     187.     7.63MB     9.46
#> 4 runif_para(n, threads = 1L)   5.01ms   9.23ms     114.     7.63MB     4.31
bench::mark(stats::rnorm(n),
            dqrng::dqrnorm(n),
            rnorm_para(n, threads = 2L),
            rnorm_para(n, threads = 1L),
            check = FALSE)[, 1:6]
#> # A tibble: 4 × 6
#>   expression                       min   median `itr/sec` mem_alloc `gc/sec`
#>   <bch:expr>                  <bch:tm> <bch:tm>     <dbl> <bch:byt>    <dbl>
#> 1 stats::rnorm(n)              70.17ms  73.85ms      13.5    7.63MB     0   
#> 2 dqrng::dqrnorm(n)             4.27ms   6.11ms     164.     7.63MB     8.72
#> 3 rnorm_para(n, threads = 2L)   2.68ms   4.98ms     205.     7.63MB     8.81
#> 4 rnorm_para(n, threads = 1L)   4.99ms   6.34ms     157.     7.63MB     6.45
bench::mark(stats::rexp(n),
            dqrng::dqrexp(n),
            rexp_para(n, threads = 2L),
            rexp_para(n, threads = 1L),
            check = FALSE)[, 1:6]
#> # A tibble: 4 × 6
#>   expression                      min   median `itr/sec` mem_alloc `gc/sec`
#>   <bch:expr>                 <bch:tm> <bch:tm>     <dbl> <bch:byt>    <dbl>
#> 1 stats::rexp(n)              51.55ms  53.26ms      18.7    7.63MB     0   
#> 2 dqrng::dqrexp(n)             4.14ms   5.59ms     179.     7.63MB     8.74
#> 3 rexp_para(n, threads = 2L)   3.16ms   5.87ms     175.     7.63MB     6.47
#> 4 rexp_para(n, threads = 1L)   6.07ms   7.67ms     126.     7.63MB     6.49
```

Here the actual implementation of the template function:

``` cpp
// Copyright 2024 Ralf Stubner
// Copyright 2024 Philippe Grosjean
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
#include <RcppParallel/RVector.h>
#include <omp.h>

namespace dqrng {
namespace extra {
template<typename Dist, typename... Params>
Rcpp::NumericVector parallel_generate(std::size_t n,
                                      std::size_t threads,
                                      std::size_t streams,
                                      bool use_substream = false,
                                      Params&&... params) {
  if (n < streams)
    streams = n;
  std::size_t stream_size = n / streams;
  std::size_t remainder = n % streams;

  // use RcppParallel::RVector as thread safe accessor
  Rcpp::NumericVector res(Rcpp::no_init(n));
  RcppParallel::RVector<double> work(res);

  // use global RNG from dqrng
  dqrng::random_64bit_accessor rng{};

#ifdef _OPENMP
  std::size_t maxthreads = omp_get_num_procs();
  if (threads > maxthreads)
    threads = maxthreads;
  // No need for more threads than there are streams
  if (threads > streams)
    threads = streams;
#endif

#pragma omp parallel num_threads(threads)
{
  std::size_t start,end;

#pragma omp for schedule(static,1)
  for (std::size_t i = 0; i < streams; ++i) {
    if (i < remainder) {
      start = i * stream_size + i;
      end = start + stream_size + 1;
    } else {
      start = i * stream_size + remainder;
      end = start + stream_size;
    }
    // private RNG in each stream; RNG with i == 0 is identical to global RNG
    auto prng = rng.clone(i, use_substream);
    prng->generate<Dist>(std::begin(work) + start, std::begin(work) + end,
                         std::forward<Params>(params)...);
  }
}
  // Make sure that the global RNG advances as well.
  rng.advance_stream(streams, use_substream);
  return res;
}
} // namespace extra
} // namespace dqrng
```

Besides the distribution of the work into (about) equal streams, the
pattern for RNG access is similar to the OpenMP example above with the
important difference that the local RNGs are not *thread-* but
*stream-specific*. This way, the result becomes independent of the used
amount of parallelism.

``` r

dqset.seed(153)
runif_para(30)
#>  [1] 0.87693642 0.14323366 0.33129746 0.07856319 0.80991119 0.37524485 0.90387542 0.38746776
#>  [9] 0.30473153 0.01102334 0.21272306 0.11975609 0.98440547 0.13373340 0.82823735 0.87196225
#> [17] 0.14920422 0.27723804 0.59308120 0.07853078 0.63040483 0.21707435 0.25876379 0.81296194
#> [25] 0.53645030 0.29976254 0.37159454 0.38683266 0.03737063 0.03359113
runif_para(30) # Different values, as expected
#>  [1] 0.646831542 0.378089116 0.493795112 0.214934597 0.501976654 0.128367803 0.012745952
#>  [8] 0.669304282 0.421289455 0.580001266 0.985460064 0.093296834 0.595594108 0.067344204
#> [15] 0.738176741 0.059677902 0.191877203 0.425571240 0.535212161 0.777199535 0.462971481
#> [22] 0.222718199 0.418285869 0.620787219 0.566432541 0.094250313 0.861051406 0.009309542
#> [29] 0.350106622 0.759479294
```

Pitfall: should you use `parallel_generate()` in concurrent threads or
streams, make sure to seed each of them with enough separate streams to
avoid overlap. For instance, with `parallel_generate(..., stream = 4)`,
you could seed first thread with something like `dqset.seed(546, 1)`,
but you must seed second thread at least on stream 5 (previous stream
plus the number of streams you reserve for `parallel_generate()`). If
you use `dqset.seed(546, 2)` on the second thread, there will be an
overlap like this:

``` r

# Seed used in the first thread
dqset.seed(546, 1); (v1 <- rnorm_para(8, streams = 4))
#> [1]  0.09489878 -0.07061554  1.05301689 -0.08166721 -0.49830640 -1.46674595 -0.27593870
#> [8] -0.88079283
# Seed used in the second thread
dqset.seed(546, 2); (v2 <- rnorm_para(8, streams = 4))
#> [1]  1.05301689 -0.08166721 -0.49830640 -1.46674595 -0.27593870 -0.88079283  1.40041447
#> [8]  0.26961801
```

Note how values 1-6 of v2 are identical to values 3-8 of v1 because of
an overlap of the streams consumed in each call to
`parallel_generate()`. You will get the same result if the two lines of
code were run in separate threads or even, separate R processes. Here,
if second
[`dqset.seed()`](https://daqana.github.io/dqrng/reference/dqrng-functions.md)
is shifted by 4 streams or more from first one, then there is no overlap
any more:

``` r

# Seed used in the first thread
dqset.seed(546, 1); (v1 <- rnorm_para(8, streams = 4))
#> [1]  0.09489878 -0.07061554  1.05301689 -0.08166721 -0.49830640 -1.46674595 -0.27593870
#> [8] -0.88079283
# Seed used in the second thread
dqset.seed(546, 5); (v2 <- rnorm_para(8, streams = 4))
#> [1]  1.40041447  0.26961801 -0.72690546 -1.52798602 -0.05317573 -0.38756318  1.61645953
#> [8]  0.68748132
```

As an alternative, when can also use a generator with support for
substreams like MWC192X:

``` r

dqRNGkind("MWC192X")
# Seed used in the first thread
dqset.seed(546, 1); (v1 <- rnorm_para(8, use_substream = TRUE, streams = 4))
#> [1] -0.2819264  0.8860270 -0.4054610 -0.1912802  1.6875880  0.7256085  0.8589592 -0.3075975
# Seed used in the second thread
dqset.seed(546, 2); (v2 <- rnorm_para(8, use_substream = TRUE, streams = 4))
#> [1]  0.92057053  1.11869229 -0.58498807 -0.02014048 -2.26198514  0.65587865  0.94747013
#> [8] -1.24540426
```

Here the results stay independent, even though the two RNG states are
only one stream appart.

[^1]: See for example
    <https://www.pcg-random.org/posts/critiquing-pcg-streams.html>.
