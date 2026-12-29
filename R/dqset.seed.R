#' @title R interface
#'
#' @description The \code{dqrng} package provides several fast random number
#'   generators together with fast functions for generating random numbers
#'   according to several standard distributions. The functions \code{dqset.seed}
#'   and \code{dqRNGkind} are modeled after the \code{base} functions
#'   \code{\link{set.seed}} and \code{\link{RNGkind}}. The functions \code{dqr<dist>}
#'   are modeled after the functions \code{r<dist>} from the \code{stats} package.
#'   However, note that the functions
#'   provided here do not accept vector arguments for the number of observations
#'   as well as the parameters describing the distribution functions. Please see
#'   \code{\link{register_methods}} if you need this functionality.
#'
#'   \code{dqrrademacher} uses a fast algorithm to generate random
#'   Rademacher variables (-1 and 1 with equal probability). To do so, it
#'   generates a random 64 bit integer and then uses each bit to generate
#'   a 0/1 variable. This generates 64 integers per random number generation.
#'
#'   \code{dqrng_get_state} and \code{dqrng_set_state} can be used to get and set
#'   the RNG's internal state. The character vector should not be manipulated directly.
#'
#' @param seed  integer scalar to seed the random number generator, or an integer vector of length 2 representing a 64-bit seed. Maybe \code{NULL}, see details.
#' @param stream  integer used for selecting the RNG stream; either a scalar or a vector of length 2
#' @param kind  string specifying the RNG (see details)
#' @param normal_kind  ignored; included for compatibility with \code{\link{RNGkind}}
#' @param n  number of  observations
#' @param min  lower limit of the uniform distribution
#' @param max  upper limit of the uniform distribution
#' @param mean  mean value of the normal distribution
#' @param sd  standard deviation of the normal distribution
#' @param rate  rate of the exponential or gamma distribution
#' @param meanlog  mean value of the distribution on the log scale
#' @param sdlog  standard deviation of the distribution on the log scale
#' @param shape  shape of the gamma distribution
#' @param scale  another way of specifying the rate for the gamma distribution
#' @param df  degrees of freedom of the chi-squared and the student t distribution
#' @param shape1,shape2  non-negative shape parameters of the beta distribution
#' @param df1,df2  degrees of freedom of the fisher f distribution
#' @param state  character vector representation of the RNG's internal state
#'
#' @return \code{dqrrademacher} returns an integer vector of length \code{n}.
#'  The other functions \code{dq<dist>} return a numeric vector of length \code{n}.
#'  \code{dqrng_get_state} returns a character vector representation of the RNG's internal state.
#'
#' @details Supported RNG kinds:
#' \describe{
#'   \item{pcg64}{The default 64 bit variant from the PCG family developed by
#'    \bibcitet{oneillPCGFamilySimple2014}. See \url{https://www.pcg-random.org/} for more details.}
#'   \item{Xoroshiro128++ and Xoshiro256++}{RNGs developed by
#'    \bibcitet{blackmanScrambledLinearPseudorandom2021}.
#'    See \url{https://prng.di.unimi.it/} for more details.
#'    The older generators Xoroshiro128+ and Xoshiro256+ should be used only for
#'    backwards compatibility.}
#'   \item{MWC192X}{A scrambled multiply-with-carry generator developed by
#'    \bibcitet{vignaScrambledMultiplywithCarryPseudorandom2026}. Jumping ahead takes time logarithmic in the distance.
#'    See \url{https://prng.di.unimi.it/} for more details.}
#'   \item{Threefry}{The 64 bit version of the 20 rounds Threefry engine \bibcitep{salmonParallelRandomNumbers2011} as
#'    provided by \code{\link[sitmo]{sitmo-package}}}
#' }
#'
#' Xoroshiro128++ is the default since it is fast, small and has good statistical
#' properties.
#'
#' Supported distribution functions:
#' \describe{
#'   \item{Uniform}{Uses \bibcitet{pulkkinenApproximatingStandardUniform2020}
#'    to generate any floating point number in \code{[0,1)} with appropriate probability.}
#'   \item{Normal, log-normal, and exponential}{Uses the Ziggurat algorithm
#'    \bibcitep{marsagliaZigguratMethodGenerating2000} in the formulation of
#'    \bibcitet{mcfarlandModifiedZigguratAlgorithm2016}.}
#'   \item{Gamma}{Uses the algorithm by \bibcitet{marsagliaSimpleMethodGenerating2000}.}
#'   \item{Chi-squared, beta, Student t, and Fisher f}{Use gamma and normal distribution.}
#'   \item{Rademacher}{Uses an efficient algorithm where every 64bit integer returned by the RNG
#'    is used to define 64 values in the output.}
#' }
#'
#' See \code{\link{generateSeedVectors}} for rapid generation of integer-vector
#' seeds that provide 64 bits of entropy. These allow full exploration of
#' the state space of the 64-bit RNGs provided in this package.
#'
#' If the provided \code{seed} is \code{NULL}, a seed is generated from R's RNG
#' without state alteration. This happens automatically when the package is loaded,
#' so that the RNG is always properly seeded. Using the function \code{dqrng_get_saved_state()}
#' one can retrieve the state of the RNG right after this initialization.
#'
#' @seealso \code{\link{set.seed}}, \code{\link{RNGkind}}, \code{\link{runif}},
#'          \code{\link{rnorm}}, \code{\link{rlnorm}}, \code{\link{rexp}}, \code{\link{rgamma}},
#'          \code{\link{rchisq}}, \code{\link{rbeta}}, \code{\link{rt}}, \code{\link{rf}},
#'          and \code{\link{Distributions}}
#' @references \bibshow{*}
#' @examples
#' library(dqrng)
#'
#' # Set custom RNG.
#' dqRNGkind("Xoshiro256++")
#'
#' # Use an integer scalar to set a seed.
#' dqset.seed(42)
#'
#' # Use integer scalars to set a seed and the stream.
#' dqset.seed(42, 123)
#'
#' # Use an integer vector to set a seed.
#' dqset.seed(c(31311L, 24123423L))
#'
#' # Use an integer vector to set a seed and a scalar to select the stream.
#' dqset.seed(c(31311L, 24123423L), 123)
#'
#' # Random sampling from distributions.
#' dqrunif(5, min = 2, max = 10)
#' dqrexp(5, rate = 4)
#' dqrnorm(5, mean = 5, sd = 3)
#'
#' # get and restore the state
#' (state <- dqrng_get_state())
#' dqrunif(5)
#' dqrng_set_state(state)
#' dqrunif(5)
#'
#' @rdname dqrng-functions
#' @export
dqset.seed <- function(seed, stream = NULL) {
  if (is.null(seed) && is_registered())
    warning("Re-initializing the RNG from R's RNG when the RNG is registered is not recommended.")
  dqset_seed(seed, stream)
  if (is.null(seed)) save_state()
}

save_state <- function() {
  state$random_state <- dqrng_get_state()
}

#' @rdname dqrng-functions
#' @export
dqrng_get_saved_state <- function() {
  state$random_state
}

#' @rdname dqrng-functions
#' @export
dqrgamma <- function(n, shape, rate = 1.0, scale = 1 / rate) {
  if (!missing(rate) && !missing(scale)) {
    if (abs(rate * scale - 1) < 1e-15)
      warning("specify 'rate' or 'scale' but not both")
    else
      stop("specify 'rate' or 'scale' but not both")
  }
  .Call(`_dqrng_dqrgamma`, n, shape, scale)
}
