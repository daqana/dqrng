context("default generator")

seed <- 1234567890

test_that("consecutive calls yield different random numbers", {
  dqset.seed(seed)
  u1 <- dqrunif(10)
  u2 <- dqrunif(10)
  expect_false(all(u1 == u2))
})

test_that("setting seed produces identical uniformly distributed numbers", {
  dqset.seed(seed)
  u1 <- dqrunif(10)
  dqset.seed(seed)
  u2 <- dqrunif(10)
  expect_equal(u1, u2)
})

test_that("saving state produces identical uniformly distributed numbers", {
  dqset.seed(seed)
  state <- dqrng_get_state()
  u1 <- dqrunif(10)
  dqrng_set_state(state)
  u2 <- dqrunif(10)
  expect_identical(u1, u2)
})

test_that("random state is saved and can be restored", {
  dqset.seed(NULL)
  u1 <- dqrunif(10)
  state <- dqrng_get_saved_state()
  dqrng_set_state(state)
  u2 <- dqrunif(10)
  expect_identical(u1, u2)
})

test_that("setting seed produces identical uniformly distributed numbers (user defined RNG)", {
  register_methods()
  dqset.seed(seed)
  u1 <- dqrunif(10)
  set.seed(seed)
  u2 <- stats::runif(10)
  expect_equal(u1, u2)
  restore_methods()
})

test_that("setting seed produces identical normaly distributed numbers", {
  dqset.seed(seed)
  n1 <- dqrnorm(10)
  dqset.seed(seed)
  n2 <- dqrnorm(10)
  expect_equal(n1, n2)
})

test_that("setting seed produces identical normaly distributed numbers (user defined RNG)", {
  register_methods()
  dqset.seed(seed)
  n1 <- dqrnorm(10)
  set.seed(seed)
  n2 <- stats::rnorm(10)
  expect_equal(n1, n2)
  restore_methods()
})

test_that("setting seed produces identical exponenetially distributed numbers", {
  dqset.seed(seed)
  n1 <- dqrexp(10)
  dqset.seed(seed)
  n2 <- dqrexp(10)
  expect_equal(n1, n2)
})

test_that("setting seed produces identical lognormaly distributed numbers", {
  dqset.seed(seed)
  ln1 <- dqrlnorm(10)
  dqset.seed(seed)
  ln2 <- dqrlnorm(10)
  expect_equal(ln1, ln2)
})

test_that("setting seed produces identical lognormaly distributed numbers (user defined RNG)", {
  register_methods()
  dqset.seed(seed)
  n1 <- dqrlnorm(10)
  set.seed(seed)
  n2 <- stats::rlnorm(10)
  expect_equal(n1, n2)
  restore_methods()
})

test_that("setting seed produces identical gamma distributed numbers", {
  # shape > 1
  dqset.seed(seed)
  g1 <- dqrgamma(10, 2)
  dqset.seed(seed)
  g2 <- dqrgamma(10, 2)
  expect_equal(g1, g2)
  # shape < 1
  dqset.seed(seed)
  g1 <- dqrgamma(10, 0.5)
  dqset.seed(seed)
  g2 <- dqrgamma(10, 0.5)
  expect_equal(g1, g2)
  # shape == 1 is just the exponential distribution
  dqset.seed(seed)
  g1 <- dqrgamma(10, 1)
  dqset.seed(seed)
  g2 <- dqrexp(10)
  expect_equal(g1, g2)
})

test_that("setting seed produces identical chi-squared distributed numbers", {
  dqset.seed(seed)
  r1 <- dqrchisq(10, 4)
  dqset.seed(seed)
  r2 <- dqrchisq(10, 4)
  expect_equal(r1, r2)
})

test_that("chi-squared produces expected results", {
  df <- 4
  r1 <- dqrchisq(1e6, df)
  expect_equal(mean(r1), df, tolerance = 0.005)
  expect_equal(var(r1), 2 * df, tolerance = 0.05)
})

test_that("setting seed produces identical beta distributed numbers", {
  dqset.seed(seed)
  r1 <- dqrbeta(10, 4, 8)
  dqset.seed(seed)
  r2 <- dqrbeta(10, 4, 8)
  expect_equal(r1, r2)
})

test_that("beta produces expected results", {
  shape1 <- 4
  shape2 <- 8
  r1 <- dqrbeta(1e6, shape1, shape2)
  expect_equal(mean(r1), shape1 / (shape1 + shape2), tolerance = 0.005)
  expect_equal(var(r1), shape1 * shape2 / ((shape1 + shape2)^2 * (shape1 + shape2 + 1)), tolerance = 0.05)
})

test_that("setting seed produces identical student t distributed numbers", {
  dqset.seed(seed)
  r1 <- dqrt(10, 4)
  dqset.seed(seed)
  r2 <- dqrt(10, 4)
  expect_equal(r1, r2)
})

test_that("student t produces expected results", {
  df <- 4
  r1 <- dqrt(1e6, df)
  expect_equal(mean(r1), 0, tolerance = 0.005)
  expect_equal(var(r1), df / (df - 2), tolerance = 0.05)
})

test_that("setting seed produces identical fisher f distributed numbers", {
  dqset.seed(seed)
  r1 <- dqrf(10, 4, 8)
  dqset.seed(seed)
  r2 <- dqrf(10, 4, 8)
  expect_equal(r1, r2)
})

test_that("fisher f produces expected results", {
  # https://mathworld.wolfram.com/F-Distribution.html
  n <- 4
  m <- 8
  r1 <- dqrf(1e6, n, m)
  expect_equal(mean(r1), m / (m - 2), tolerance = 0.005)
  expect_equal(var(r1), 2 * m^2 * (m + n - 2) / (n * (m - 2)^2 * (m - 4)), tolerance = 0.05)
})

test_that("gamma produces warning or error when both shape and rate are specified", {
  expect_warning(dqrgamma(10, 2, rate = 2, scale = 0.5), "specify 'rate' or 'scale' but not both")
  expect_error(dqrgamma(10, 2, rate = 5, scale = 0.5), "specify 'rate' or 'scale' but not both")
})


test_that("numbers are generated in the correct range", {
  dqset.seed(seed)
  u <- dqrunif(1e4, min = 10, max = 12)
  expect_true(all(u >= 10) && all(u < 12))
})

test_that("numbers can be generated in maximum range", {
  dqset.seed(seed)
  max <- .Machine$double.xmax
  u <- dqrunif(1e4, min = -max, max = max)
  expect_true(all(u >= -max) && all(u < max))
})

test_that("min and max can be equal", {
  dqset.seed(seed)
  u <- dqrunif(5, min = 10, max = 10)
  expect_true(all(u == 10))
})

test_that("min must not be larger than max", {
  dqset.seed(seed)
  expect_error(dqrunif(5, min = 10, max = 9),
               "'min' must not be larger than 'max'!")
})

test_that("is_registered works", {
  expect_false(is_registered())
  expect_no_error(dqset.seed(NULL))

  register_methods()
  expect_true(is_registered())
  expect_warning(dqset.seed(NULL),
                 "Re-initializing the RNG from R's RNG when the RNG is registered is not recommended.")
  restore_methods()
  expect_false(is_registered())
  expect_no_error(dqset.seed(NULL))
})
