# dqrng: Fast Pseudo Random Number Generators

Several fast random number generators are provided as C++ header only
libraries: The PCG family by O'Neill (2014
<https://www.cs.hmc.edu/tr/hmc-cs-2014-0905.pdf>) as well as the
Xoroshiro / Xoshiro family by Blackman and Vigna (2021
[doi:10.1145/3460772](https://doi.org/10.1145/3460772) ) and the
scrambled multiply-with-carry generator MWC192X by Vigna (2026
[doi:10.48550/arXiv.2610.27313](https://doi.org/10.48550/arXiv.2610.27313)
). In addition fast functions for generating random numbers according to
several standard distributions are included. The Ziggurat algorithm
originally proposed by Marsaglia and Tsang (2000
[doi:10.18637/jss.v005.i08](https://doi.org/10.18637/jss.v005.i08) ) in
the reformulation of McFarland (2016
[doi:10.1080/00949655.2015.1060234](https://doi.org/10.1080/00949655.2015.1060234)
) is used for normal, log-normal, and exponential random draws. The gama
distribution uses the algorithm by Marsaglia and Tsang (2000
[doi:10.1145/358407.358414](https://doi.org/10.1145/358407.358414) ) The
fast sampling methods support weighted and unweighted sampling both with
and without replacement. These functions are exported to R and as a C++
interface and are enabled for use with the default 64 bit generator from
the PCG family, Xoroshiro128+/++/\*\*, Xoshiro256+/++/\*\* and MWC192X
as well as the 64 bit version of the 20 rounds Threefry engine (Salmon
et al., 2011
[doi:10.1145/2063384.2063405](https://doi.org/10.1145/2063384.2063405) )
as provided by the package 'sitmo'.

## See also

Useful links:

- <https://daqana.github.io/dqrng/>

- <https://github.com/daqana/dqrng>

- Report bugs at <https://github.com/daqana/dqrng/issues>

## Author

**Maintainer**: Ralf Stubner <ralf.stubner@gmail.com>
([ORCID](https://orcid.org/0009-0009-1908-106X))

Authors:

- Ralf Stubner <ralf.stubner@gmail.com>
  ([ORCID](https://orcid.org/0009-0009-1908-106X))

Other contributors:

- daqana GmbH \[copyright holder\]

- David Blackman (Xoroshiro / Xoshiro family) \[copyright holder\]

- Melissa O'Neill <oneill@pcg-random.org> (PCG family) \[copyright
  holder\]

- Sebastiano Vigna <vigna@acm.org> (Xoroshiro / Xoshiro family, MWC192X)
  \[contributor, copyright holder\]

- Aaron Lun \[contributor\]

- Kyle Butts <kyle.butts@colorado.edu> \[contributor\]

- Henrik Sloot \[contributor\]

- Philippe Grosjean ([ORCID](https://orcid.org/0000-0002-2694-9471))
  \[contributor\]

- Apache Software Foundation (Ziggurat implementation) \[copyright
  holder\]

- Pekka Pulkkinen (Float64full) \[copyright holder\]

- Valerio Gherardi ([ORCID](https://orcid.org/0000-0002-8215-3013))
  \[copyright holder\]
