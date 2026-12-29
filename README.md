
<!-- README.md is generated from README.Rmd. Please edit that file -->

[![R build
status](https://github.com/daqana/dqrng/workflows/R-CMD-check/badge.svg)](https://github.com/daqana/dqrng/actions)
[![CRAN
status](https://www.r-pkg.org/badges/version/dqrng)](https://cran.r-project.org/package=dqrng)
[![dqrng status
badge](https://daqana.r-universe.dev/badges/dqrng)](https://daqana.r-universe.dev/dqrng)
[![Coverage
status](https://codecov.io/gh/daqana/dqrng/branch/main/graph/badge.svg)](https://app.codecov.io/github/daqana/dqrng?branch=main)
[![Downloads](https://cranlogs.r-pkg.org/badges/dqrng?color=brightgreen)](https://www.r-pkg.org/pkg/dqrng)
[![CII Best
Practices](https://bestpractices.coreinfrastructure.org/projects/2157/badge)](https://bestpractices.coreinfrastructure.org/projects/2157)

# dqrng

The dqrng package provides fast random number generators (RNG) with good
statistical properties for usage with R. It combines these RNGs with
fast distribution functions to sample from uniform, normal or
exponential distributions. Both the RNGs and the distribution functions
are distributed as C++ header-only library.

## Installation

The currently released version is available from CRAN via

``` r
install.packages("dqrng")
```

Intermediate releases can also be obtained via
[r-universe](https://daqana.r-universe.dev/dqrng):

``` r
install.packages('dqrng', repos = c(
  rstub = 'https://daqana.r-universe.dev',
  CRAN = 'https://cloud.r-project.org'))
```

## Example

Using the provided RNGs from R is deliberately similar to using R’s
build-in RNGs:

``` r
library(dqrng)
dqset.seed(42)
dqrunif(5, min = 2, max = 10)
#> [1] 9.266963 4.644899 9.607483 3.635770 4.742639
dqrexp(5, rate = 4)
#> [1] 0.09339723 0.22462179 0.02179038 0.13413214 0.25341749
```

They are quite a bit faster, though:

``` r
N <- 1e4
bm <- bench::mark(rnorm(N), dqrnorm(N), check = FALSE)
bm[, 1:4]
#> # A tibble: 2 × 4
#>   expression      min   median `itr/sec`
#>   <bch:expr> <bch:tm> <bch:tm>     <dbl>
#> 1 rnorm(N)    596.3µs  692.6µs     1277.
#> 2 dqrnorm(N)   41.3µs   46.4µs    17933.
```

This is also true for the provided sampling functions with replacement:

``` r
m <- 1e7
n <- 1e5
bm <- bench::mark(sample.int(m, n, replace = TRUE),
                  sample.int(1e3*m, n, replace = TRUE),
                  dqsample.int(m, n, replace = TRUE),
                  dqsample.int(1e3*m, n, replace = TRUE),
                  check = FALSE)
bm[, 1:4]
#> # A tibble: 4 × 4
#>   expression                                     min   median `itr/sec`
#>   <bch:expr>                                <bch:tm> <bch:tm>     <dbl>
#> 1 sample.int(m, n, replace = TRUE)            5.38ms   6.08ms      163.
#> 2 sample.int(1000 * m, n, replace = TRUE)     6.97ms   8.11ms      125.
#> 3 dqsample.int(m, n, replace = TRUE)        528.04µs 623.49µs     1468.
#> 4 dqsample.int(1000 * m, n, replace = TRUE) 572.55µs 681.93µs     1252.
```

And without replacement:

``` r
bm <- bench::mark(sample.int(m, n),
                  sample.int(1e3*m, n),
                  sample.int(m, n, useHash = TRUE),
                  dqsample.int(m, n),
                  dqsample.int(1e3*m, n),
                  check = FALSE)
#> Warning: Some expressions had a GC in every iteration; so filtering is
#> disabled.
bm[, 1:4]
#> # A tibble: 5 × 4
#>   expression                            min   median `itr/sec`
#>   <bch:expr>                       <bch:tm> <bch:tm>     <dbl>
#> 1 sample.int(m, n)                  46.44ms  49.54ms      17.8
#> 2 sample.int(1000 * m, n)           10.97ms  14.53ms      69.4
#> 3 sample.int(m, n, useHash = TRUE)   8.36ms  13.62ms      70.5
#> 4 dqsample.int(m, n)                 1.65ms   1.82ms     355. 
#> 5 dqsample.int(1000 * m, n)          1.73ms   2.25ms     309.
```

Note that sampling from `10^10` elements triggers “long-vector support”
in R.

It is also possible to use weighted sampling both with replacement:

``` r
m <- 1e6
n <- 1e4
prob <- dqrunif(m)
bm <- bench::mark(sample.int(m, n, replace = TRUE, prob = prob),
                  dqsample.int(m, n, replace = TRUE, prob = prob),
                  check = FALSE)
bm[, 1:4]
#> # A tibble: 2 × 4
#>   expression                                           min   median `itr/sec`
#>   <bch:expr>                                      <bch:tm> <bch:tm>     <dbl>
#> 1 sample.int(m, n, replace = TRUE, prob = prob)    22.94ms  24.33ms      39.8
#> 2 dqsample.int(m, n, replace = TRUE, prob = prob)   5.76ms   5.96ms     166.
```

And without replacement:

``` r
bm <- bench::mark(sample.int(m, n, prob = prob),
                  dqsample.int(m, n, prob = prob),
                  check = FALSE)
bm[, 1:4]
#> # A tibble: 2 × 4
#>   expression                           min   median `itr/sec`
#>   <bch:expr>                      <bch:tm> <bch:tm>     <dbl>
#> 1 sample.int(m, n, prob = prob)     14.34s   14.34s    0.0697
#> 2 dqsample.int(m, n, prob = prob)   5.09ms   5.34ms  184.
```

Especially for weighted sampling without replacement the performance
advantage compared with R’s default methods is particularly large.

In addition the RNGs provide support for multiple independent streams
for parallel usage:

``` r
N <- 1e7
dqset.seed(42, 1)
u1 <- dqrunif(N)
dqset.seed(42, 2)
u2 <- dqrunif(N)
cor(u1, u2)
#> [1] -0.0002188717
```

It is also possible to register the supplied generators as user-supplied
RNGs. This way `set.seed()` and `dqset.seed()` influence both
`(dq)runif` and `(dq)rnorm` in the same way. This is also true for other
`r<dist>` functions, but note that `rexp` and `dqrexp` still give
different results:

``` r
register_methods()
set.seed(4711); runif(5)
#> [1] 0.3143534 0.7835753 0.1443660 0.1109871 0.6433407
set.seed(4711); dqrunif(5)
#> [1] 0.3143534 0.7835753 0.1443660 0.1109871 0.6433407
dqset.seed(4711); rnorm(5)
#> [1]  0.6654198 -0.8923028  0.4976067  0.3005745 -1.3271454
dqset.seed(4711); dqrnorm(5)
#> [1]  0.6654198 -0.8923028  0.4976067  0.3005745 -1.3271454
set.seed(4711); rt(5, 10)
#> [1]  0.88822324  0.46105715 -0.71982183  0.01101503  2.58380468
dqset.seed(4711); rt(5, 10)
#> [1]  0.88822324  0.46105715 -0.71982183  0.01101503  2.58380468
set.seed(4711); rexp(5, 10)
#> [1] 0.0950560698 0.0567150561 0.1541222748 0.2512966671 0.0002175758
set.seed(4711); dqrexp(5, 10)
#> [1] 0.05629027 0.15690836 0.05865178 0.02995967 0.06641618
restore_methods()
```

## Feedback

All feedback (bug reports, security issues, feature requests, …) should
be provided as [issues](https://github.com/daqana/dqrng/issues).
