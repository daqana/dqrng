# pre-compute long running vignettes
# * the vignettes/orig folder is ignored by R CMD build
# * the files start with an '_' so that {pkgdown} ignores them
library(dqrng)
dqRNGkind("default")

precompute <- function(source, target) {
  if (!file.exists(target) || file.mtime(source) > file.mtime(target)) {
    message("Precomputing ", target)
    knitr::knit(source, output = target)
  }
}

precompute("vignettes/orig/_dqrng.Rmd", "vignettes/dqrng.Rmd")
precompute("vignettes/orig/_parallel.Rmd", "vignettes/parallel.Rmd")
precompute("vignettes/orig/_sample.Rmd", "vignettes/sample.Rmd")
