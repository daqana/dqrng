# Changelog

## dqrng (development version)

### Breaking changes

- Update required C++ standard to C++17, although this version is only
  requested if the necessary features are not available by default
  already.
- New and faster algorithms for normal and exponential distributed radom
  numbers, using a modified Ziggurat method. This implies that all calls
  of `dqrnorm` and `dqrexp` will produce different results than previous
  versions. The same is true when `dqrng::normal_distribution` and
  `dqrng::exponential_distribution` are used from C++
  ([\#119](https://github.com/daqana/dqrng/pull/119) fixing
  [\#65](https://github.com/daqana/dqrng/issues/65) and
  [\#85](https://github.com/daqana/dqrng/issues/85)).
- New method algorithm for computing uniform integers within the half
  open range `[0,1)`. This algorithm can produce any floating point
  value within that range with appropriate likelihood, including those
  with very small values. This is particularly useful when using the
  inverse of a distributions cumulated distribution function for drawing
  random variates. However, this implies that all calls of `dqrunif`
  will produce different results than previous versions. The same is
  true when `dqrng::uniform_distribution` is used from C++
  ([\#119](https://github.com/daqana/dqrng/pull/119) fixing
  [\#65](https://github.com/daqana/dqrng/issues/65) and
  [\#85](https://github.com/daqana/dqrng/issues/85)).
- Changed logic when using PCG64 for parallel computing. When close-by
  streams are used, the first values are often very similar, c.f.
  <https://github.com/imneme/pcg-cpp/issues/108>. The first value after
  a stream change therefore is discarded
  ([\#113](https://github.com/daqana/dqrng/pull/113) fixing
  [\#115](https://github.com/daqana/dqrng/issues/115)).
- Changed logic in `dqrng::extra::parallel_generate`: Now the global RNG
  is set to a stream beyond the already used ones
  ([\#113](https://github.com/daqana/dqrng/pull/113) fixing
  [\#115](https://github.com/daqana/dqrng/issues/115)).
- Removed the deprecated scalar functions
  [`dqrng::runif`](https://rdrr.io/r/stats/Uniform.html),
  [`dqrng::rnorm`](https://rdrr.io/r/stats/Normal.html) and
  [`dqrng::rexp`](https://rdrr.io/r/stats/Exponential.html) available
  from `dqrng.h`. As a replacement you can use the new functions
  `dqrng::extra::runif`, `dqrng::extra::rnorm` and `dqrng::extra::rexp`
  available from `dqrng_extra/scalar.h`
  ([\#117](https://github.com/daqana/dqrng/pull/117) fixing
  [\#112](https://github.com/daqana/dqrng/issues/112)).

### Other changes

- New RNG: MWC192X, a scrambled multiply-with-carry generator by
  Sebastiano Vigna, in `mwc192x.h`. Its `jump(n)` and `long_jump(n)`
  methods take time logarithmic in `n` (Sebastiano Vigna in
  [\#109](https://github.com/daqana/dqrng/issues/109) fixing
  [\#108](https://github.com/daqana/dqrng/issues/108))
- Save the state of the RNG after initialization from R’s RNG via
  `dqset.seed(NULL)`. Restoring this seed allows for reproducability
  without the need to seed explicitly
  ([\#114](https://github.com/daqana/dqrng/pull/114) fixing
  [\#104](https://github.com/daqana/dqrng/issues/104))
- New methods `dqclusterSetRNGStream` and `dqrng_advance_stream` to
  simplify parallel usage from R, especially with `parallel` type
  clusters. Im prove documentation in parallel vignette.
  ([\#114](https://github.com/daqana/dqrng/pull/113) partially fixing
  [\#38](https://github.com/daqana/dqrng/issues/38))
- New method `dqrlnorm` for generating random variates following a
  lognormal distribution
  ([\#119](https://github.com/daqana/dqrng/pull/119)).
- Implement own `minimal_bit_set` and drop LinkingTo relationship for
  `BH` ([\#119](https://github.com/daqana/dqrng/pull/119)).
- Remove custom `mystdint.h`
  ([\#119](https://github.com/daqana/dqrng/pull/119)).
- Implement `is_registered` and `dqrmvt`, which requires the RNG to be
  registered in order to work properly
  ([\#121](https://github.com/daqana/dqrng/pull/121) fixing
  [\#120](https://github.com/daqana/dqrng/issues/120)).
- New method `dqrgamma` for generating random variates following a gamma
  distribution ([\#122](https://github.com/daqana/dqrng/pull/122)).
- Implement weighted sampling with and without replacement.
  ([\#72](https://github.com/daqana/dqrng/pull/72) fixing
  [\#18](https://github.com/daqana/dqrng/issues/18),
  [\#45](https://github.com/daqana/dqrng/issues/45) and
  [\#52](https://github.com/daqana/dqrng/issues/52))
- New methods `dqrchisq`, `dqrbeta`, `dqrt`, and `dqrf` for generating
  random variates following a chi-squared, beta, Student t, and Fisher f
  distribution ([\#128](https://github.com/daqana/dqrng/pull/128)).

## dqrng 0.4.1

CRAN release: 2024-05-28

- Fix an UBSAN error found by CRAN
  ([\#90](https://github.com/daqana/dqrng/pull/90) fixing
  [\#89](https://github.com/daqana/dqrng/issues/89))
- Fix a compilation error when the compiler does not provide a 128bit
  integer type ([\#90](https://github.com/daqana/dqrng/pull/90) fixing
  [\#88](https://github.com/daqana/dqrng/issues/88))
- Disable PCG64 on MacOS PowerPC
  ([\#91](https://github.com/daqana/dqrng/pull/91) fixing
  [\#88](https://github.com/daqana/dqrng/issues/88))

## dqrng 0.4.0

CRAN release: 2024-05-15

### Breaking changes

- The default RNG has changed from Xoroshiro128+ to Xoroshiro128++. The
  older generators Xoroshiro128+ and Xoshiro256+ are still available but
  should only be used for backward compatibility or for generating
  floating point numbers, i.e. not sampling etc.
  ([\#57](https://github.com/daqana/dqrng/pull/57) fixing
  [\#56](https://github.com/daqana/dqrng/issues/56))
- The `dqrng::rng64_t` type has been changed to use `Rcpp::XPtr` instead
  of `std::shared_ptr` and the functions from `dqrng_sample.h` now
  expect a reference to `dqrng::random_64bit_generator` instead of
  `dqrng::rng64_t` ([\#70](https://github.com/daqana/dqrng/pull/70)
  fixing [\#63](https://github.com/daqana/dqrng/issues/63))

### Other changes

- Decoupled the ‘sitmo’ package. It is now possible to use, e.g., the
  distribution functions from the header-only library without having an
  explicit `LinkingTo: sitmo`.
- Make the internal RNG accessible from the outside (Henrik Sloot fixing
  [\#41](https://github.com/daqana/dqrng/issues/41) in
  [\#58](https://github.com/daqana/dqrng/pull/58))
- Add Xoroshiro128\*\*/++ and Xoshiro256\*\*/++ to `xoshiro.h`
- Allow uniform and normal distributions to be registered as
  user-supplied RNG within R. This happens automatically if the option
  `dqrng.register_methods` is set to `TRUE`.
- Add missing inline attributes and limit the included Rcpp headers in
  `dqrng_types.h` ([\#75](https://github.com/daqana/dqrng/pull/75)
  together with Paul Liétar)
- Add I/O methods for the RNG’s internal state (fixing
  [\#66](https://github.com/daqana/dqrng/issues/66) in
  [\#78](https://github.com/daqana/dqrng/pull/78))
- Extend `random_64bit_generator` with additional convenience methods
  (fixing [\#64](https://github.com/daqana/dqrng/issues/64) in
  [\#79](https://github.com/daqana/dqrng/pull/79))
  - A `clone(stream)` method to allow using the global RNG state for
    parallel computation. Note that for consistency with the other
    provided RNGs, `stream` is counted relative to the current stream
    for PCG64.
  - New methods `variate<dist>(param)`,
    `generate<dist>(container, param)` etc. using and inspired by
    [`randutils`](https://www.pcg-random.org/posts/ease-of-use-without-loss-of-power.html).
- The scalar functions
  [`dqrng::runif`](https://rdrr.io/r/stats/Uniform.html),
  [`dqrng::rnorm`](https://rdrr.io/r/stats/Normal.html) and
  [`dqrng::rexp`](https://rdrr.io/r/stats/Exponential.html) available
  from `dqrng.h` have been deprecated and will be removed in a future
  release. Please use the more flexible and faster
  `dqrng::random_64bit_accessor` together with `variate<Dist>()`
  instead. The same applies to `dqrng::uniform01` from
  `dqrng_distribution.h`, which can be replaced by the member function
  `dqrng::random_64bit_generator::uniform01`.
- New template function `dqrng::extra::parallel_generate` in
  `dqrng_extra/parallel_generate.h` as an example for using the global
  RNG in a parallel context (fixing
  [\#77](https://github.com/daqana/dqrng/issues/77) in
  [\#82](https://github.com/daqana/dqrng/issues/82) together with
  Philippe Grosjean)

## dqrng 0.3.2

CRAN release: 2023-11-29

- Recreate RcppExports.cpp with current development version of Rcpp to
  fix WARN on CRAN

## dqrng 0.3.1

CRAN release: 2023-08-30

- new method `dqrrademacher` for drawing Rademacher weights (Kyle Butts
  in [\#50](https://github.com/daqana/dqrng/pull/50) fixing
  [\#49](https://github.com/daqana/dqrng/pull/49))
- Move sampling methods to separate header file, allowing for parallel
  usage.
- New method `dqrmvnorm` sampling from a multivariate normal
  distribution. This uses the methods implemented in the `mvtnorm`
  package and uses `dqrnorm`.

## dqrng 0.3.0

CRAN release: 2021-05-01

### Breaking changes

- The initial state of `dqrng`’s RNG is based on R’s RNG, which used to
  advance R’s RNG state. The implementation has been changed to preserve
  R’s RNG state, which is less surprising but can change the outcome of
  current scripts. ([\#44](https://github.com/daqana/dqrng/pull/34)
  fixing [\#43](https://github.com/daqana/dqrng/issues/33))

### Other changes

- For uniform random numbers take short-cut for min == max and throw
  error for min \> max ([\#34](https://github.com/daqana/dqrng/pull/34)
  fixing [\#33](https://github.com/daqana/dqrng/issues/33))

## dqrng 0.2.1

CRAN release: 2019-05-17

- Make template specialisations `inline` and include required standard
  headers (Aaron Lun in [\#29](https://github.com/daqana/dqrng/pull/29)
  fixing [\#28](https://github.com/daqana/dqrng/issues/28))
- Add workaround for new C++ compiler with old libc
  ([\#30](https://github.com/daqana/dqrng/pull/30) fixing
  [\#27](https://github.com/daqana/dqrng/issues/27))
- update maintainer’s email address

## dqrng 0.2.0

CRAN release: 2019-04-22

- Add R side support for selecting multiple streams for parallel usage.
- Implement `long_jump()` for Xo(ro)shiro as alternative to `jump()`
  providing fewer streams with longer period.
- Handle R’s RNG scope properly during initialisation.
- New functions `dqsample` and `dqsample.int` using an unbiased sampling
  algorithm.
- Use `R_unif_index()` instead of `unif_rand()` to retrieve random data
  from R’s RNG in
  [`generateSeedVectors()`](https://daqana.github.io/dqrng/reference/generateSeedVectors.md).
- Scalar RNGs in the C++ API: dqrng::runif, dqrng::rnorm and dqrng::rexp

## dqrng 0.1.1

CRAN release: 2019-03-11

- Use template specializations to avoid compiler warnings during tests
  (Aaron Lun in [\#16](https://github.com/daqana/dqrng/pull/16))
- Do not expect a particular error message on MacOS and skip exception
  throwing tests on Solaris.

## dqrng 0.1.0

CRAN release: 2019-03-04

### Breaking changes

- An integer vector instead of a single `int` is used for seeding (Aaron
  Lun in [\#10](https://github.com/daqana/dqrng/pull/10))
  - Single integer seeds lead to a different RNG state than before.
  - `dqrng::dqset_seed()` expects a `Rcpp::IntegerVector` instead of an
    `int`
- Support for Mersenne-Twister has been removed, Xoroshiro128+ is now
  the default.

### Other changes

- New method
  [`generateSeedVectors()`](https://daqana.github.io/dqrng/reference/generateSeedVectors.md)
  for generating a list of random `int` vectors from R’s RNG. These
  vectors can be used as seed (Aaron Lun in
  [\#10](https://github.com/daqana/dqrng/issues/10)).
- The initial state of the default RNG is now based on R’s RNG.

## dqrng 0.0.5

CRAN release: 2019-01-31

- New RNG: Threefry from package ‘sitmo’
- Update PCG Headers (c.f.
  [\#8](https://github.com/daqana/dqrng/issues/8))
- Unit-Tests for the C++ interface
- Define STRICT_R_HEADERS to prepare for future Rcpp (c.f.
  [\#6](https://github.com/daqana/dqrng/issues/6))

## dqrng 0.0.4

CRAN release: 2018-06-08

- Fix critical bug w.r.t. setting seeds
- Use time in addition to `std::random_device` as source of the default
  seed, since `std::random_device` is deterministic with MinGW (c.f.
  [\#2](https://github.com/daqana/dqrng/issues/2))
- Add jump() method to Xoshiro256+ and Xoroshiro128+
- New vignette on parallel usage

## dqrng 0.0.3

CRAN release: 2018-05-14

- PCG has been patched to compile on Solaris.

## dqrng 0.0.2

CRAN release: 2018-05-11

- `dqrng_distribution.h` can now be used independently of Rcpp
- Replace `xorshift.hpp` and `xoroshiro.hpp` with `xoshiro.h`. This
  implementation is directly derived from the original C
  implementations. It provides v1.0 of Xoroshiro128+ and Xoshiro256+.

## dqrng 0.0.1

- First public release.
