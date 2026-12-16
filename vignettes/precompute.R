# pre-compute long running vignettes
# * the vignettes/orig folder is ignored by R CMD build
# * the files start with an '_' so that {pkgdown} ignores them
library(dqrng)
dqRNGkind("default")
knitr::knit("vignettes/orig/_dqrng.Rmd", output = "vignettes/dqrng.Rmd")
knitr::knit("vignettes/orig/_parallel.Rmd", output = "vignettes/parallel.Rmd")
knitr::knit("vignettes/orig/_sample.Rmd", output = "vignettes/sample.Rmd")
