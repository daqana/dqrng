# pre-compute long running vignettes
library(dqrng)
dqRNGkind("default")
knitr::knit("vignettes/orig/_dqrng.Rmd", output = "vignettes/dqrng.Rmd")
knitr::knit("vignettes/orig/_parallel.Rmd", output = "vignettes/parallel.Rmd")
knitr::knit("vignettes/orig/_sample.Rmd", output = "vignettes/sample.Rmd")
