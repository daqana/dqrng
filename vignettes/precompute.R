# pre-compute long running vignettes
library(dqrng)
dqRNGtype("default")
knitr::knit("vignettes/dqrng.Rmd.orig", output = "vignettes/dqrng.Rmd")
knitr::knit("vignettes/parallel.Rmd.orig", output = "vignettes/parallel.Rmd")
knitr::knit("vignettes/sample.Rmd.orig", output = "vignettes/sample.Rmd")
