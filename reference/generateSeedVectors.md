# Generate seed as a integer vector

Generate seed as a integer vector

## Usage

``` r
generateSeedVectors(nseeds, nwords = 2L)
```

## Arguments

- nseeds:

  Integer scalar, number of seeds to generate.

- nwords:

  Integer scalar, number of words to generate per seed.

## Value

A list of length `n`, where each element is an integer vector that
contains `nwords` words (i.e., `32*nwords` bits) of randomness.

## Details

Each seed is encoded as an integer vector with the most significant bits
at the start of the vector. Each integer vector is converted into an
unsigned integer (in C++ or otherwise) by the following procedure:

1.  Start with a sum of zero.

2.  Add the first value of the vector.

3.  Left-shift the sum by 32.

4.  Add the next value of the vector, and repeat.

The aim is to facilitate R-level generation of seeds with sufficient
randomness to cover the entire state space of pseudo-random number
generators that require more than the ~32 bits available in an `int`. It
also preserves the integer nature of the seed, thus avoiding problems
with casting double-precision numbers to integers.

It is possible for the seed vector to contain `NA_integer_` values. This
should not be cause for alarm, as R uses `-INT_MAX` to encode missing
values in integer vectors.

## Author

Aaron Lun

## Examples

``` r
generateSeedVectors(10, 2)
#> [[1]]
#> [1] 1242142574 -855805877
#> 
#> [[2]]
#> [1]   14186159 -374570305
#> 
#> [[3]]
#> [1] -1633552569   225235951
#> 
#> [[4]]
#> [1]  878727164 -993872483
#> 
#> [[5]]
#> [1] 2089174502 -827235297
#> 
#> [[6]]
#> [1]  378753609 1398090134
#> 
#> [[7]]
#> [1] -1915960266  -720289206
#> 
#> [[8]]
#> [1]  386093483 2124588419
#> 
#> [[9]]
#> [1] 1598077149  442261977
#> 
#> [[10]]
#> [1] -1150831826    36372016
#> 

generateSeedVectors(5, 4)
#> [[1]]
#> [1]  755071073  642354501 -303370170 1753882445
#> 
#> [[2]]
#> [1] 1861535598  766340594 -363345662 1762815562
#> 
#> [[3]]
#> [1] -1091342888  1851938954   857384407 -2039743189
#> 
#> [[4]]
#> [1] 1553171146  162555852 1823419856 1875870636
#> 
#> [[5]]
#> [1]  1845456228 -1554993727  -912971098  -996081397
#> 
```
