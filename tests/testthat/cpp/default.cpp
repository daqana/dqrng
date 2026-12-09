#include <Rcpp.h>
// [[Rcpp::plugins(cpp17)]]
// [[Rcpp::depends(dqrng)]]
#include <dqrng.h>

// [[Rcpp::export]]
bool consecutive_calls(Rcpp::IntegerVector seed) {
  dqrng::dqset_seed(seed);
  Rcpp::NumericVector u1 = dqrng::dqrunif(10);
  Rcpp::NumericVector u2 = dqrng::dqrunif(10);
  return Rcpp::is_true(Rcpp::all(u1 == u2));
}

// [[Rcpp::export]]
bool seed_uniform(Rcpp::IntegerVector seed) {
  dqrng::dqset_seed(seed);
  Rcpp::NumericVector u1 = dqrng::dqrunif(10);
  dqrng::dqset_seed(seed);
  Rcpp::NumericVector u2 = dqrng::dqrunif(10);
  return Rcpp::is_true(Rcpp::all(u1 == u2));
}

// [[Rcpp::export]]
bool seed_normal(Rcpp::IntegerVector seed) {
  dqrng::dqset_seed(seed);
  Rcpp::NumericVector n1 = dqrng::dqrnorm(10);
  dqrng::dqset_seed(seed);
  Rcpp::NumericVector n2 = dqrng::dqrnorm(10);
  return Rcpp::is_true(Rcpp::all(n1 == n2));
}

// [[Rcpp::export]]
bool seed_exponential(Rcpp::IntegerVector seed) {
  dqrng::dqset_seed(seed);
  Rcpp::NumericVector e1 = dqrng::dqrexp(10);
  dqrng::dqset_seed(seed);
  Rcpp::NumericVector e2 = dqrng::dqrexp(10);
  return Rcpp::is_true(Rcpp::all(e1 == e2));
}

#include <dqrng_extra/scalar.h>

// [[Rcpp::export]]
bool seed_uniform_scalar(Rcpp::IntegerVector seed) {
  dqrng::dqset_seed(seed);
  double u1 = dqrng::extra::runif();
  dqrng::dqset_seed(seed);
  double u2 = dqrng::extra::runif();
  return u1 == u2;
}

// [[Rcpp::export]]
bool seed_uniform_scalar_min_eq_max(Rcpp::IntegerVector seed) {
  dqrng::dqset_seed(seed);
  double m = 47.11;
  double u = dqrng::extra::runif(m, m);
  return u == m;
}

// [[Rcpp::export]]
bool seed_uniform_scalar_min_gt_max(Rcpp::IntegerVector seed) {
  dqrng::dqset_seed(seed);
  double min = 47.11;
  double max = 42;
  double u = dqrng::extra::runif(min, max);
  return u >= min && u <= max;
}

// [[Rcpp::export]]
bool seed_normal_scalar(Rcpp::IntegerVector seed) {
  dqrng::dqset_seed(seed);
  double n1 = dqrng::extra::rnorm();
  dqrng::dqset_seed(seed);
  double n2 = dqrng::extra::rnorm();
  return n1 == n2;
}

// [[Rcpp::export]]
bool seed_exponential_scalar(Rcpp::IntegerVector seed) {
  dqrng::dqset_seed(seed);
  double u1 = dqrng::extra::rexp();
  dqrng::dqset_seed(seed);
  double u2 = dqrng::extra::rexp();
  return u1 == u2;
}
