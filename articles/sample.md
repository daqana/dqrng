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
n <- 1e6
size <- 1e4
bm <- bench::mark(sample.int(n, size, replace = TRUE),
                  sample.int(1e4*n, size, replace = TRUE),
                  dqsample.int(n, size, replace = TRUE),
                  dqsample.int(1e4*n, size, replace = TRUE),
                  check = FALSE)
knitr::kable(bm[, 1:5])
```

| expression | min | median | itr/sec | mem_alloc |
|:---|---:|---:|---:|---:|
| sample.int(n, size, replace = TRUE) | 356.9µs | 696.7µs | 1398.542 | 39.1KB |
| sample.int(10000 \* n, size, replace = TRUE) | 681.2µs | 821.1µs | 1079.798 | 78.2KB |
| dqsample.int(n, size, replace = TRUE) | 50.4µs | 55µs | 15290.122 | 43.8KB |
| dqsample.int(10000 \* n, size, replace = TRUE) | 57.5µs | 63.1µs | 13315.079 | 82.9KB |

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
n <- 1e6
size <- 6e5
bm <- bench::mark(sample.int(n, size),
                  dqsample.int(n, size),
                  check = FALSE, min_iterations = 50)
knitr::kable(bm[, 1:5])
```

| expression            |    min | median |  itr/sec | mem_alloc |
|:----------------------|-------:|-------:|---------:|----------:|
| sample.int(n, size)   | 55.2ms | 67.7ms | 14.54421 |     6.1MB |
| dqsample.int(n, size) | 15.1ms | 19.1ms | 50.51600 |     6.1MB |

For lower sampling ratios a set based rejection sampling algorithm is
used by dqrng. In principle, R can make use of a similar algorithm based
on a hashset. However, it is only used for larger input vectors even
though it is faster than the default method. The algorithm in dqrng,
which is based on a
[bitset](https://lemire.me/blog/2012/11/13/fast-sets-of-integers/), is
even faster, though:

``` r

library(dqrng)
n <- 1e6
size <- 1e4
bm <- bench::mark(sample.int(n, size),
                  sample.int(n, size, useHash = TRUE),
                  dqsample.int(n, size),
                  check = FALSE)
knitr::kable(bm[, 1:5])
```

| expression                          |      min |   median |   itr/sec | mem_alloc |
|:------------------------------------|---------:|---------:|----------:|----------:|
| sample.int(n, size)                 |   1.14ms |   1.52ms |  548.7606 |    3.85MB |
| sample.int(n, size, useHash = TRUE) | 473.92µs | 537.92µs | 1628.9109 |  167.16KB |
| dqsample.int(n, size)               | 163.62µs | 273.84µs | 3927.7015 |   39.11KB |

As one decreases the sampling rate even more, dqrng switches to a
hashset based rejection sampling. Both hashset based methods have
similar performance and are much faster than R’s default method.

``` r

library(dqrng)
n <- 1e6
size <- 1e2
bm <- bench::mark(sample.int(n, size),
                  sample.int(n, size, useHash = TRUE),
                  dqsample.int(n, size),
                  check = FALSE)
knitr::kable(bm[, 1:5])
```

| expression                          |      min |  median |    itr/sec | mem_alloc |
|:------------------------------------|---------:|--------:|-----------:|----------:|
| sample.int(n, size)                 | 485.12µs | 597.9µs |   1360.929 |    3.81MB |
| sample.int(n, size, useHash = TRUE) |  12.18µs |  14.8µs |  55662.641 |    1.48KB |
| dqsample.int(n, size)               |   5.29µs |   5.9µs | 135467.264 |      448B |

For larger sampling ranges R uses the hashset by default, though
`dqsample.int` is still faster:

``` r

library(dqrng)
n <- 1e10
size <- 1e5
bm <- bench::mark(sample.int(n, size),
                  dqsample.int(n, size),
                  check = FALSE)
knitr::kable(bm[, 1:5])
```

| expression            |     min |  median |  itr/sec | mem_alloc |
|:----------------------|--------:|--------:|---------:|----------:|
| sample.int(n, size)   | 11.26ms | 14.61ms |  68.5061 |    1.76MB |
| dqsample.int(n, size) |  1.83ms |  3.06ms | 262.4329 |   781.3KB |

The case of of weighted sampling is more complicated. In addition to
with or without replacement, one also has to consider the distribution
of weights: Is it fairly even as produced by
[`dqrunif()`](https://daqana.github.io/dqrng/reference/dqrng-functions.md)?
Or is the weight concentrated in one or only a few possibilities? Here
only a few examples for weighted sampling both with replacement:

``` r

n <- 1e6
size <- 1e4
prob <- dqrunif(n)
bm <- bench::mark(sample.int(n, size, replace = TRUE, prob = prob),
                  dqsample.int(n, size, replace = TRUE, prob = prob),
                  check = FALSE)
knitr::kable(bm[, 1:5])
```

| expression | min | median | itr/sec | mem_alloc |
|:---|---:|---:|---:|---:|
| sample.int(n, size, replace = TRUE, prob = prob) | 24.58ms | 29.77ms | 32.46962 | 11.5MB |
| dqsample.int(n, size, replace = TRUE, prob = prob) | 5.79ms | 6.84ms | 143.10204 | 39.1KB |

And without replacement:

``` r

bm <- bench::mark(sample.int(n, size, prob = prob),
                  dqsample.int(n, size, prob = prob),
                  check = FALSE)
knitr::kable(bm[, 1:5])
```

| expression                         |    min | median |     itr/sec | mem_alloc |
|:-----------------------------------|-------:|-------:|------------:|----------:|
| sample.int(n, size, prob = prob)   |  21.2s |  21.2s |   0.0471656 |    11.5MB |
| dqsample.int(n, size, prob = prob) | 5.89ms | 6.48ms | 149.8353384 |    39.1KB |

Especially for weighted sampling without replacement the performance
advantage compared with R’s default methods can be particularly large.

There are also specialized functions for the case `n = 2` with both
weighted and un-weighted sampling:

``` r

n <- 2
prob <- dqrunif(n)
bm <- bench::mark(sample.int(n, size, replace = TRUE),
                  dqsample.int(n, size, replace = TRUE),
                  sample.int(n, size, replace = TRUE, prob = prob),
                  dqsample.int(n, size, replace = TRUE, prob = prob),
                  check = FALSE)
knitr::kable(bm[, 1:5])
```

| expression | min | median | itr/sec | mem_alloc |
|:---|---:|---:|---:|---:|
| sample.int(n, size, replace = TRUE) | 219.7µs | 232.3µs | 3955.523 | 39.1KB |
| dqsample.int(n, size, replace = TRUE) | 20.7µs | 21.6µs | 41920.514 | 39.1KB |
| sample.int(n, size, replace = TRUE, prob = prob) | 134.3µs | 139.9µs | 6545.584 | 39.1KB |
| dqsample.int(n, size, replace = TRUE, prob = prob) | 43.6µs | 49µs | 17086.822 | 39.1KB |

## Technicalities

The following methods are used for sampling without replacement. The
algorithms are presented in R-like pseudo code, even though the real
implementation is in C++. For sampling rates above 50%, a partial
[Fisher-Yates
shuffle](https://en.wikipedia.org/wiki/Fisher%E2%80%93Yates_shuffle) is
used:

``` r

no_replace_shuffle <- function(n, size) {
  tmp <- seq_len(n)
  for (i in seq_len(size))
    swap(tmp[i], tmp[i + random_int(n-i)])
  tmp[1:size]
}
```

where `random_int(n-i)` returns a random integer in `[0, n-i]`. Since
the full population is kept in memory, this method is only suitable for
high selection rates. One could expect that [reservoir
sampling](https://en.wikipedia.org/wiki/Reservoir_sampling) should work
well for lower selection rates. However, in my tests set based
algorithms were faster:

``` r

no_replace_set <- function(n, size) {
  result <- vector(mode = "...", length = size) # integer or numeric
  elems <- new(set, n, size) # set object for storing size objects out of n possible values
  for (i in seq_len(size))
    while (TRUE) {
      v = random_int(n)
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
i.e. a vector of `n` bits each representing one of the possible values.
For lower sampling rates the memory usage of this algorithm is to
expensive, which is why a hashset[^1] is used, since there the used
memory scales with `size` and not with `n`. One could expect that
[Robert Floyd’s sampling
algorithm](https://stackoverflow.com/a/2394292/8416610) (Bentley and
Floyd 1987) would be superior, but this was not the case in my tests,
probably because it requires a final shuffling of the result to get a
random *permutation* instead of a random *combination*.[^2]

So far only un-weighted sampling was considered. However, the some of
the algorithms can be used for weighted sampling, when `random_int(n)`,
which uniformly selects one of `n` elements, is replaced with a function
that selects one of `n` elements based on their weights. One such
algorithm is stochastic acceptance (Lipowski and Lipowska 2012), which
is particularly well suited in combination with fast RNGs:

> 1.  Select randomly one of the individuals (say, $`i`$). The selection
>     is done with uniform probability $`1/n`$, which does not depend on
>     the individual’s fitness $`w_i`$.
> 2.  With probability $`w_i/w_\max`$, where
>     $`w_\max = \max\{w_i\}_{i=1}^n`$ is the maximal fitness in the
>     population, the selection is accepted. Otherwise, the procedure is
>     repeated from step 1 (i.e., in the case of rejection, another
>     selection attempt is made).

For sampling with replacement the above algorithm can be directly
applied. For sampling without replacement together with the set based
rejection sampling, one might consider updating $`w_\max`$ whenever the
element with the maximum weight has been selected. However, this is not
necessary since one can stick to the original $`w_\max`$ at the cost of
a slightly reduced acceptance rate.

The stochastic acceptance method works well when the weights are more or
less uniform. However, the performance degrades quickly when the weight
is concentrated on one or only a few items. In this case, the alias
method is used, which has been originally suggested by Walker (1974,
1977) in the efficient formulation of Vose (1991), which is also used by
R in certain cases. Keith Schwarz (2011) gives a detailed introduction
into this method. At a high level one takes the given weight
distribution and reallocates weight above the average weight to other
entries, keeping track of these via an alias table. The next steps are
than almost the same as previously:

> 1.  Select randomly one of the individuals (say, $`i`$). The selection
>     is done with uniform probability $`1/n`$, which does not depend on
>     the individual’s fitness $`w_i`$.
> 2.  With probability $`w_i/w_\mathrm{mean}`$, where
>     $`w_\mathrm{mean} = \mathrm{mean}\{w_i\}_{i=1}^n`$ is the average
>     fitness in the population, the selection is accepted. Otherwise,
>     the individual from the alias table is accepted.

This algorithm could also be combined with set-based rejection sampling
in the case of sampling without replacement. In my tests I have not
really seen a huge difference between the two methods when combined with
set-based rejection sampling, though. This does make intuitive sense,
since once the weight distribution becomes uneven, the likely elements
will get selected quickly. Any further hits on these elements, which are
still very likely, will be blocked by the set of already selected
values. So while stochastic acceptance plus set-based rejection should
work for even weight distribution and low selection ratios, we will need
something else for uneven weight distribution and high selection ratios.

An obvious choice is the streaming Algorithm A from Efraimidis and
Spirakis (2006) in the exponential formulation of Müller (2026, 2016),
which is sometimes referred to as Gumbel-Max-Trick (Yellott 1977; Vieira
2014). A very simple implementation of this method can be given in R
directly:

``` r

sample_exponential_rank <- function (size, prob) {
  head(order(rexp(prob)/prob), size)
}
```

Even in this simple form this is already faster than R’s method,
especially for large populations. In addition, it is more robust in
certain edge cases, e.g., R’s method should not select the zero weight
element `5` here:

``` r

sample_exponential_rank(4, c(1, 1, 1, 1e-18, 0))
#> [1] 3 1 2 4

sample.int(5, 4, prob = c(1, 1, 1, 1e-18, 0))
#> [1] 1 2 3 5
```

When should one switch between the different methods? One measure for
the “evenness” of the weight distribution is the max-to-mean ratio
`max(prob) / mean(prob)`, which ranges between `1` for a constant
distribution and `n` when all weight is concentrated in one element.
This corresponds to the number of tries one expects stochastic
acceptance to use before selecting an element. An equivalent measure is
the sum-to-max ratio `sum(prob) / max(prob)`, which ranges between `n`
for a constant distribution and `1` when all weight is concentrated in
one element. For weighted sampling with replacement, alias sampling is
used if `sum(prob) / max(prob) < size * n / (n + size)`, otherwise
sampling with stochastic acceptance. For weighted sampling without
replacement, exponential rank is used if `sum(prob) / max(prob) < size`,
otherwise set-based rejection sampling with stochastic acceptance.

## Refernces

Bentley, Jon, and Bob Floyd. 1987. “Programming Pearls: A Sample of
Brilliance.” *Communications of the ACM* 30 (9): 754–57.
<https://doi.org/10.1145/30401.315746>.

Efraimidis, Pavlos S., and Paul G. Spirakis. 2006. “Weighted Random
Sampling with a Reservoir.” *Information Processing Letters* 97 (5):
181–85. <https://doi.org/10.1016/j.ipl.2005.11.003>.

Keith Schwarz. 2011. *Darts, Dice, and Coins*.
<https://www.keithschwarz.com/darts-dice-coins/>.

Lipowski, Adam, and Dorota Lipowska. 2012. “Roulette-Wheel Selection via
Stochastic Acceptance.” *Physica A: Statistical Mechanics and Its
Applications* 391 (6): 2193–96.
<https://doi.org/10.1016/j.physa.2011.12.004>.

Müller, Kirill. 2016. *Accelerating Weighted Random Sampling Without
Replacement*.
<https://ethz.ch/content/dam/ethz/special-interest/baug/ivt/ivt-dam/vpl/reports/1101-1200/ab1141.pdf>.

Müller, Kirill. 2026. *wrswoR: Weighted Random Sampling Without
Replacement*. <https://krlmlr.github.io/wrswoR/>.

Vieira, Tim. 2014. “Gumbel-Max Trick and Weighted Reservoir Sampling.”
In *Graduate Descent*.
<https://timvieira.github.io/blog/gumbel-max-trick-and-weighted-reservoir-sampling/>.

Vose, M. D. 1991. “A Linear Algorithm for Generating Random Numbers with
a Given Distribution.” *IEEE Transactions on Software Engineering* 17
(9): 972–75. <https://doi.org/10.1109/32.92917>.

Walker, Alastair J. 1974. “New Fast Method for Generating Discrete
Random Numbers with Arbitrary Frequency Distributions.” *Electronics
Letters* 10 (8): 127. <https://doi.org/10.1049/el:19740097>.

Walker, Alastair J. 1977. “An Efficient Method for Generating Discrete
Random Variables with General Distributions.” *ACM Transactions on
Mathematical Software* 3 (3): 253–56.
<https://doi.org/10.1145/355744.355749>.

Yellott, John I. 1977. “The Relationship Between Luce’s Choice Axiom,
Thurstone’s Theory of Comparative Judgment, and the Double Exponential
Distribution.” *Journal of Mathematical Psychology* 15 (2): 109–44.
<https://doi.org/10.1016/0022-2496(77)90026-8>.

[^1]: For the specialists: Open addressing with a power-of-two size
    between 1.5 and 3 times `size`, identity hash function for the
    stored integers and quadratic probing.

[^2]: That is true for algorithm F2. There is also algorithm P, which
    would produce a random permutation, but that requires some
    specialized data structure.
