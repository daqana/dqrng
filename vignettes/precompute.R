# pre-compute long running vignettes
# * the vignettes/orig folder is ignored by R CMD build
# * the files start with an '_' so that {pkgdown} ignores them
library(dqrng)
dqRNGkind("default")
force_comp <- FALSE
precompute <- function(source, target, force_comp = FALSE) {
  if (force_comp || !file.exists(target) || file.mtime(source) > file.mtime(target)) {
    message("Precomputing ", target)
    knitr::knit(source, output = target)
  }
}

precompute("vignettes/_dqrng.Rmd", "vignettes/dqrng.Rmd", force_comp)
precompute("vignettes/_parallel.Rmd", "vignettes/parallel.Rmd", force_comp)
precompute("vignettes/_sample.Rmd", "vignettes/sample.Rmd", force_comp)
