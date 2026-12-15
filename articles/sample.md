# Fast sampling methods

Random sampling from a fixed set is used in many areas of statistical
computing. The performance of this operation can be critical, especially
when the sampled set is large. The fast RNGs provided in this package
make very fast sampling possible when combined with suitably fast
algorithms.

## Benchmarks

By combining fast RNGs with a fast methods for creating [integers in a
range](https://www.pcg-random.org/posts/bounded-rands.html) one gets
good performance for sampling with replacement:

``` r

library(dqrng)
m <- 1e6
n <- 1e4
bm <- bench::mark(sample.int(m, n, replace = TRUE),
                  sample.int(1e4*m, n, replace = TRUE),
                  dqsample.int(m, n, replace = TRUE),
                  dqsample.int(1e4*m, n, replace = TRUE),
                  check = FALSE)
knitr::kable(bm[, 1:5])
```

| expression | min | median | itr/sec | mem_alloc |
|:---|---:|---:|---:|---:|
| sample.int(m, n, replace = TRUE) | 307.6µs | 353.6µs | 2490.769 | 39.1KB |
| sample.int(10000 \* m, n, replace = TRUE) | 682.1µs | 798.7µs | 1094.989 | 78.2KB |
| dqsample.int(m, n, replace = TRUE) | 54.7µs | 68.2µs | 12087.214 | 39.1KB |
| dqsample.int(10000 \* m, n, replace = TRUE) | 60.6µs | 66.7µs | 11776.800 | 82.9KB |

Note that sampling from `10^10` integers triggers “[long-vector
support](https://stat.ethz.ch/R-manual/R-devel/library/base/html/LongVectors.html)”
in R.

When sampling *without* replacement one has to consider an appropriate
algorithm for making sure that no entry is repeated. When more than 50%
of the population are sampled, dqrng shuffles an appropriate part of the
full list and returns that. The algorithm used in R is similar but dqrng
has the edge with respect to performance:

``` r

library(dqrng)
m <- 1e6
n <- 6e5
bm <- bench::mark(sample.int(m, n),
                  dqsample.int(m, n),
                  check = FALSE, min_iterations = 50)
knitr::kable(bm[, 1:5])
```

| expression         |    min | median |  itr/sec | mem_alloc |
|:-------------------|-------:|-------:|---------:|----------:|
| sample.int(m, n)   | 66.4ms | 73.6ms | 11.95449 |     6.1MB |
| dqsample.int(m, n) | 16.6ms | 18.8ms | 48.44048 |     6.1MB |

For lower sampling ratios a set based rejection sampling algorithm is
used by dqrng. In principle, R can make use of a similar algorithm based
on a hashset. However, it is only used for larger input vectors even
though it is faster than the default method. The algorithm in dqrng,
which is based on a
[bitset](https://lemire.me/blog/2012/11/13/fast-sets-of-integers/), is
even faster, though:

``` r

library(dqrng)
m <- 1e6
n <- 1e4
bm <- bench::mark(sample.int(m, n),
                  sample.int(m, n, useHash = TRUE),
                  dqsample.int(m, n),
                  check = FALSE)
knitr::kable(bm[, 1:5])
```

| expression                       |      min |  median |   itr/sec | mem_alloc |
|:---------------------------------|---------:|--------:|----------:|----------:|
| sample.int(m, n)                 |   1.13ms |   1.5ms |  492.6761 |    3.85MB |
| sample.int(m, n, useHash = TRUE) | 477.79µs | 619.8µs | 1279.5575 |  167.16KB |
| dqsample.int(m, n)               | 162.65µs |   185µs | 4279.1224 |   39.11KB |

As one decreases the sampling rate even more, dqrng switches to a
hashset based rejection sampling. Both hashset based methods have
similar performance and are much faster than R’s default method.

``` r

library(dqrng)
m <- 1e6
n <- 1e2
bm <- bench::mark(sample.int(m, n),
                  sample.int(m, n, useHash = TRUE),
                  dqsample.int(m, n),
                  check = FALSE)
knitr::kable(bm[, 1:5])
```

| expression                       |      min |  median |    itr/sec | mem_alloc |
|:---------------------------------|---------:|--------:|-----------:|----------:|
| sample.int(m, n)                 | 485.82µs | 773.8µs |   1094.621 |    3.81MB |
| sample.int(m, n, useHash = TRUE) |  12.49µs |  14.8µs |  49762.092 |    1.48KB |
| dqsample.int(m, n)               |   4.44µs |   5.1µs | 149144.624 |      448B |

For larger sampling ranges R uses the hashset by default, though
`dqsample.int` is still faster:

``` r

library(dqrng)
m <- 1e10
n <- 1e5
bm <- bench::mark(sample.int(m, n),
                  dqsample.int(m, n),
                  check = FALSE)
knitr::kable(bm[, 1:5])
```

| expression         |    min |  median |   itr/sec | mem_alloc |
|:-------------------|-------:|--------:|----------:|----------:|
| sample.int(m, n)   | 15.3ms | 16.69ms |  57.93778 |    1.76MB |
| dqsample.int(m, n) | 1.74ms |  3.43ms | 235.78768 |   781.3KB |

## Technicalities

The following methods are used for sampling without replacement. The
algorithms are presented in R-like pseudo code, even though the real
implementation is in C++. For sampling rates above 50%, a partial
[Fisher-Yates
shuffle](https://en.wikipedia.org/wiki/Fisher%E2%80%93Yates_shuffle) is
used:

``` r

no_replace_shuffle <- function(m, n) {
  tmp <- seq_len(m)
  for (i in seq_len(n))
    swap(tmp[i], tmp[i + random_int(m-i)])
  tmp[1:n]
}
```

where `random_int(m-i)` returns a random integer in `[0, m-i]`. Since
the full population is kept in memory, this method is only suitable for
high selection rates. One could expect that [reservoir
sampling](https://en.wikipedia.org/wiki/Reservoir_sampling) should work
well for lower selection rates. However, in my tests set based
algorithms were faster:

``` r

no_replace_set <- function(m, n) {
  result <- vector(mode = "...", length = n) # integer or numeric
  elems <- new(set, m, n) # set object for storing n objects out of m possible values
  for (i in seq_len(n))
    while (TRUE) {
      v = random_int(m)
      if (elems.insert(v)) {
        result[i] = v
        break
      }
    }
  result
}
```

Here `elems.insert(v)` returns `TRUE` if the insert was successful,
i.e. `v` was not in `elems` before, and `FALSE` otherwise. There are
different strategies for implementing such a set. For intermediate
sampling rates (currently between 0.1% and 50%) dqrng uses a bitset,
i.e. a vector of `m` bits each representing one of the possible values.
For lower sampling rates the memory usage of this algorithm is to
expensive, which is why a hashset[^1] is used, since there the used
memory scales with `n` and not with `m`. One could expect that [Robert
Floyd’s sampling algorithm](https://stackoverflow.com/a/2394292/8416610)
would be superior, but this was not the case in my tests, probably
because it requires a final shuffling of the result to get a random
*permutation* instead of a random *combination*.

[^1]: For the specialists: Open addressing with a power-of-two size
    between 1.5 and 3 times `n`, identity hash function for the stored
    integers and quadratic probing.
