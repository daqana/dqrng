#' @useDynLib dqrng, .registration = TRUE
#' @importFrom Rcpp evalCpp
"_PACKAGE"

release_bullets <-function() {
  c(
    "Pre-render vignettes with long running content",
    "Manual GHA 'R CMD check'",
    "Reverse dependency checks"
  )
}
