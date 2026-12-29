# Unbiased Random Samples and Permutations

Unbiased Random Samples and Permutations

## Usage

``` r
dqsample(x, size, replace = FALSE, prob = NULL)

dqsample.int(n, size = n, replace = FALSE, prob = NULL)
```

## Arguments

- x:

  either a vector of one or more elements from which to choose, or a
  positive integer.

- size:

  a non-negative integer giving the number of items to choose.

- replace:

  should sampling be with replacement?

- prob:

  a vector of probability weights for obtaining the elements of the
  vector being sampled.

- n:

  a positive number, the number of items to choose from.

## Details

Used algorithms for weighted sampling:

- Alias sampling:

  Used for weighted sampling with replacement ([Walker
  1974](#reference++walkerNewFastMethod1974); [Walker
  1977](#reference++walkerEfficientMethodGenerating1977); [Vose
  1991](#reference++voseLinearAlgorithmGenerating1991))

- Stochastic acceptance:

  Used for weighted sampling with replacement and together with set-base
  rejection sampling for weighted sampling without replacement
  ([Lipowski and Lipowska
  2012](#reference++lipowskiRoulettewheelSelectionStochastic2012);
  [Keith Schwarz 2011](#reference++keithschwarzDartsDiceCoins2011))

- Exponential rank, a.k.a Gumbel-Max trick:

  Used for weighted sampling without replacement ([Efraimidis and
  Spirakis 2006](#reference++efraimidisWeightedRandomSampling2006);
  [Müller 2016](#reference++mullerAcceleratingWeightedRandom2016);
  [Yellott 1977](#reference++yellottRelationshipLucesChoice1977);
  [Vieira 2014](#reference++vieiraGumbelMaxTrickWeighted2014))

## References

Efraimidis PS, Spirakis PG (2006). “Weighted Random Sampling with a
Reservoir.” *Information Processing Letters*, **97**(5), 181–185. ISSN
00200190.
[doi:10.1016/j.ipl.2005.11.003](https://doi.org/10.1016/j.ipl.2005.11.003)
. <https://linkinghub.elsevier.com/retrieve/pii/S002001900500298X>.

Keith Schwarz (2011). “Darts, Dice, and Coins.”
<https://www.keithschwarz.com/darts-dice-coins/>.

Lipowski A, Lipowska D (2012). “Roulette-Wheel Selection via Stochastic
Acceptance.” *Physica A: Statistical Mechanics and its Applications*,
**391**(6), 2193–2196. ISSN 03784371.
[doi:10.1016/j.physa.2011.12.004](https://doi.org/10.1016/j.physa.2011.12.004)
. 1109.3627, <http://arxiv.org/abs/1109.3627>.

Müller K (2016). “Accelerating Weighted Random Sampling without
Replacement.”
<https://ethz.ch/content/dam/ethz/special-interest/baug/ivt/ivt-dam/vpl/reports/1101-1200/ab1141.pdf>.

Vieira T (2014). “Gumbel-Max Trick and Weighted Reservoir Sampling.”
<https://timvieira.github.io/blog/gumbel-max-trick-and-weighted-reservoir-sampling/>.

Vose M (1991). “A Linear Algorithm for Generating Random Numbers with a
given Distribution.” *IEEE Transactions on Software Engineering*,
**17**(9), 972–975. ISSN 00985589.
[doi:10.1109/32.92917](https://doi.org/10.1109/32.92917) .
<http://ieeexplore.ieee.org/document/92917/>.

Walker AJ (1974). “New Fast Method for Generating Discrete Random
Numbers with Arbitrary Frequency Distributions.” *Electronics Letters*,
**10**(8), 127. ISSN 00135194.
[doi:10.1049/el:19740097](https://doi.org/10.1049/el%3A19740097) .
<https://digital-library.theiet.org/content/journals/10.1049/el_19740097>.

Walker AJ (1977). “An Efficient Method for Generating Discrete Random
Variables with General Distributions.” *ACM Transactions on Mathematical
Software*, **3**(3), 253–256. ISSN 0098-3500, 1557-7295.
[doi:10.1145/355744.355749](https://doi.org/10.1145/355744.355749) .
<https://dl.acm.org/doi/10.1145/355744.355749>.

Yellott JI (1977). “The Relationship between Luce's Choice Axiom,
Thurstone's Theory of Comparative Judgment, and the Double Exponential
Distribution.” *Journal of Mathematical Psychology*, **15**(2), 109–144.
ISSN 0022-2496.
[doi:10.1016/0022-2496(77)90026-8](https://doi.org/10.1016/0022-2496%2877%2990026-8)
. <https://www.sciencedirect.com/science/article/pii/0022249677900268>.

## See also

[`vignette("sample", package = "dqrng")`](https://daqana.github.io/dqrng/articles/sample.md),
[`sample`](https://rdrr.io/r/base/sample.html) and
[`sample.int`](https://rdrr.io/r/base/sample.html)
