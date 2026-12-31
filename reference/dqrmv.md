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
#> [1] 1.112252 2.027930
var(x)
#>          [,1]     [,2]
#> [1,] 4.094916 1.830310
#> [2,] 1.830310 2.934654
plot(x)

## X ~ t_3(0, diag(2))
register_methods()
x <- dqrmvt(100, sigma = diag(2), df = 3) # t_3(0, diag(2)) sample
plot(x)

restore_methods()
```
