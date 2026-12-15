# Multivariate Distributions

These functions use the corresponding implementation in `mvtnorm` but
replace `rnorm` with `dqrnorm`. Note that `dqrmvt` only works when the
RNG is registered as "user-defined".

## Usage

``` r
dqrmvnorm(n, ...)

dqrmvt(n, ...)
```

## Arguments

- n:

  number of observations

- ...:

  forwarded to [`rmvnorm`](https://rdrr.io/pkg/mvtnorm/man/Mvnorm.html)

## Value

numeric matrix of multivariate normal or t-distributed variables

## See also

[`rmvnorm`](https://rdrr.io/pkg/mvtnorm/man/Mvnorm.html),
[`rmvt`](https://rdrr.io/pkg/mvtnorm/man/Mvt.html), and
[`register_methods`](https://daqana.github.io/dqrng/reference/user-supplied-rng.md)

## Examples

``` r
sigma <- matrix(c(4,2,2,3), ncol=2)
x <- dqrmvnorm(n=500, mean=c(1,2), sigma=sigma)
colMeans(x)
#> [1] 0.9063267 1.9537903
var(x)
#>          [,1]     [,2]
#> [1,] 3.818302 1.743171
#> [2,] 1.743171 2.717849
plot(x)

## X ~ t_3(0, diag(2))
register_methods()
x <- dqrmvt(100, sigma = diag(2), df = 3) # t_3(0, diag(2)) sample
plot(x)

restore_methods()
```
