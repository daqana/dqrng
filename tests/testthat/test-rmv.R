context("multivariate generators")

seed <- 1234567890
sigma <- matrix(c(4,2,2,3), ncol=2)
mean <- c(1,2)

test_that("consecutive calls yield different random numbers (normal)", {
  skip_if_not_installed("mvtnorm")
  dqset.seed(seed)
  n1 <- dqrmvnorm(10, mean = mean, sigma=sigma)
  n2 <- dqrmvnorm(10, mean = mean, sigma=sigma)
  expect_false(all(n1 == n2))
})

test_that("dqrmvt produces error when RNG is not registered", {
  skip_if_not_installed("mvtnorm")
  dqset.seed(seed)
  expect_error(dqrmvt(10, sigma=sigma), "RNG must be configured as user-supplied.")
})

test_that("consecutive calls yield different random numbers (t)", {
  skip_if_not_installed("mvtnorm")
  register_methods()
  dqset.seed(seed)
  t1 <- dqrmvt(10, sigma=sigma)
  t2 <- dqrmvt(10, sigma=sigma)
  expect_false(all(t1 == t2))
  restore_methods()
})

test_that("setting seed produces identical normaly distributed numbers", {
  skip_if_not_installed("mvtnorm")
  dqset.seed(seed)
  n1 <- dqrmvnorm(10, mean = mean, sigma=sigma)
  dqset.seed(seed)
  n2 <- dqrmvnorm(10, mean = mean, sigma=sigma)
  expect_equal(n1, n2)
})

test_that("setting seed produces identical t distributed numbers, regardless of used method", {
  skip_if_not_installed("mvtnorm")
  register_methods()
  dqset.seed(seed)
  t1 <- dqrmvt(10, sigma=sigma)
  set.seed(seed)
  t2 <- dqrmvt(10, sigma=sigma)
  expect_equal(t1, t2)
  restore_methods()
})

test_that("Means and variance as expected",{
  skip_if_not_installed("mvtnorm")
  dqset.seed(seed)
  n1 <- dqrmvnorm(1e5, mean = mean, sigma=sigma)
  expect_equal(mean, colMeans(n1), tolerance = 0.01)
  expect_equal(sigma, var(n1), tolerance = 0.01)
})
