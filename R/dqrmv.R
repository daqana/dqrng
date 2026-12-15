#' @title Multivariate Distributions
#'
#' @description These functions use the corresponding implementation in \code{mvtnorm}
#'    but replace \code{rnorm} with \code{dqrnorm}. Note that \code{dqrmvt} only works
#'    when the RNG is registered as "user-defined".
#'
#' @param n  number of  observations
#' @param ... forwarded to \code{\link[mvtnorm]{rmvnorm}}
#'
#' @return numeric matrix of multivariate normal or t-distributed variables
#' @seealso \code{\link[mvtnorm]{rmvnorm}}, \code{\link[mvtnorm]{rmvt}},
#'          and \code{\link{register_methods}}
#'
#' @export
#'
#' @rdname dqrmv
#' @examplesIf requireNamespace("mvtnorm", quietly = TRUE)
#' sigma <- matrix(c(4,2,2,3), ncol=2)
#' x <- dqrmvnorm(n=500, mean=c(1,2), sigma=sigma)
#' colMeans(x)
#' var(x)
#' plot(x)
dqrmvnorm <- function(n, ...) {
  if (!requireNamespace("mvtnorm", quietly = TRUE)) {
    stop("Package \"mvtnorm\" must be installed to use this function.", call. = FALSE) # nocov
  }
  mvtnorm::rmvnorm(n, ..., rnorm = dqrnorm)
}

#' @export
#'
#' @rdname dqrmv
#' @examplesIf requireNamespace("mvtnorm", quietly = TRUE)
#' ## X ~ t_3(0, diag(2))
#' register_methods()
#' x <- dqrmvt(100, sigma = diag(2), df = 3) # t_3(0, diag(2)) sample
#' plot(x)
#' restore_methods()
dqrmvt <- function(n, ...) {
  if (!requireNamespace("mvtnorm", quietly = TRUE)) {
    stop("Package \"mvtnorm\" must be installed to use this function.", call. = FALSE) # nocov

  }
  if (!is_registered()) {
    stop("RNG must be configured as user-supplied.")
  }
  mvtnorm::rmvt(n, ..., rnorm = dqrnorm)
}
