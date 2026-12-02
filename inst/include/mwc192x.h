/*
 Written in 2023-2026 by Sebastiano Vigna (vigna@acm.org)

 To the extent possible under law, the author has dedicated all copyright
 and related and neighboring rights to this software to the public domain
 worldwide. This software is distributed without any warranty.

 See <http://creativecommons.org/publicdomain/zero/1.0/>. */

#ifndef MWC192X_H
#define MWC192X_H 1

#include <array>
#include <mystdint.h>
#include <functional>
#include <iostream>

namespace dqrng {

/* This is MWC192X 1.0, a scrambled multiply-with-carry generator with
 64-bit digits, lag two, and period approximately 2^191, from "Scrambled
 Multiply-with-Carry Pseudorandom Number Generators" by Sebastiano Vigna
 (https://arxiv.org/abs/2610.27313). It is one of the fastest generators
 available, and it passes all tests we are aware of.

 The output is the most recent digit xored with the carry (scrambler X).
 The underlying generator simulates a multiplicative congruential generator
 with prime modulus m = 0xff4e24dd418f5433 * 2^128 - 1 and multiplier
 2^-64 mod m, so jumping ahead by n steps is a multiplication of the state
 x + y * 2^64 + c * 2^128 by a power of the multiplier modulo m: jump(n)
 and long_jump(n) take time logarithmic in n.

 The state must be seeded so that 0 < c < 0xff4e24dd418f5432. The seed()
 functions initialize x, y, and c to valid values using the output of the
 given function, or of a splitmix64 generator seeded with the given seed. */

class mwc192x {
public:
  using result_type = uint64_t;

private:
  static constexpr uint64_t MWC_A2 = 0xff4e24dd418f5433ULL;
  using words = std::array<uint64_t, 3>;

#if defined(__SIZEOF_INT128__)
  __extension__ typedef unsigned __int128 uint128_t;
  // y and c are kept in a single 128-bit integer, y + c * 2^64: with three
  // 64-bit members, GCC merges two of the stores of operator() into a vector
  // store, which is much slower when the state lives in memory.
  uint64_t x;
  uint128_t yc;
  uint64_t get_y() const { return static_cast<uint64_t>(yc); }
  uint64_t get_c() const { return static_cast<uint64_t>(yc >> 64); }
  void set(const uint64_t _x, const uint64_t _y, const uint64_t _c) {
    x = _x;
    yc = static_cast<uint128_t>(_c) << 64 | _y;
  }
#else
  uint64_t x, y, c;
  uint64_t get_y() const { return y; }
  uint64_t get_c() const { return c; }
  void set(const uint64_t _x, const uint64_t _y, const uint64_t _c) {
    x = _x;
    y = _y;
    c = _c;
  }
#endif

  struct SplitMix {
    SplitMix(const uint64_t& k) : state(k) {}

    uint64_t operator() () {
      uint64_t z = (state += 0x9e3779b97f4a7c15ULL);
      z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
      z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
      return z ^ (z >> 31);
    }

  private:
    uint64_t state;
  };

  // Returns the lower 64 bits of a * x + c and stores the upper 64 bits in hi.
  static uint64_t mul_add(const uint64_t a, const uint64_t x, const uint64_t c, uint64_t& hi) {
#if defined(__SIZEOF_INT128__)
    const uint128_t t = static_cast<uint128_t>(a) * x + c;
    hi = static_cast<uint64_t>(t >> 64);
    return static_cast<uint64_t>(t);
#else
    // Schoolbook multiplication on 32-bit halves; each partial product can
    // absorb two 32-bit addends without overflow.
    const uint64_t mask = 0xffffffffULL;
    const uint64_t a0 = a & mask, a1 = a >> 32, x0 = x & mask, x1 = x >> 32;
    const uint64_t t0 = a0 * x0 + (c & mask);
    const uint64_t t1 = a0 * x1 + (t0 >> 32) + (c >> 32);
    const uint64_t t2 = a1 * x0 + (t1 & mask);
    hi = a1 * x1 + (t1 >> 32) + (t2 >> 32);
    return (t2 << 32) | (t0 & mask);
#endif
  }

  // Minimal modular arithmetic on little-endian 192-bit numbers, used only by
  // the jump functions. Multiplication modulo m uses Montgomery's method on
  // 32-bit limbs, so that 64-bit products suffice: mont_mul() computes
  // a * b / 2^192 mod m, and a number is in Montgomery form when it is
  // multiplied by 2^192 modulo m. This code was inspired by the CUDA
  // implementation of the generators of this family in NVIDIA's CCCL, for
  // which Rory Mitchell suggested the method.

  static words modulus() {
    return words{{0xffffffffffffffffULL, 0xffffffffffffffffULL, MWC_A2 - 1}};
  }

  static bool ge(const words& a, const words& b) {
    for (int i = 2; i >= 0; --i)
      if (a[i] != b[i]) return a[i] > b[i];
    return true;
  }

  // Returns the 32-bit limb of index i of a
  static uint64_t limb(const words& a, const int i) {
    return static_cast<uint32_t>(a[i / 2] >> (i % 2 * 32));
  }

  // Returns a * b / 2^192 mod m, for b < m (Montgomery multiplication)
  static words mont_mul(const words& a, const words& b) {
    const words m = modulus();
    uint32_t t[7] = {0};
    for (int i = 0; i < 6; ++i) {
      // t = (t + a_i * b + u * m) / 2^32, where u makes the division exact:
      // as m = -1 mod 2^32, u is the lowest limb of t + a_i * b
      const uint64_t ai = limb(a, i);
      const uint64_t u = static_cast<uint32_t>(t[0] + ai * limb(b, 0));
      uint64_t cb = 0, cm = 0;
      for (int j = 0; j < 6; ++j) {
        cb += t[j] + ai * limb(b, j);
        cm += static_cast<uint32_t>(cb) + u * limb(m, j);
        if (j != 0) t[j - 1] = static_cast<uint32_t>(cm);
        cb >>= 32;
        cm >>= 32;
      }
      cb += t[6] + cm;
      t[5] = static_cast<uint32_t>(cb);
      t[6] = static_cast<uint32_t>(cb >> 32);
    }
    words r;
    for (int i = 0; i < 3; ++i)
      r[i] = t[2 * i] | static_cast<uint64_t>(t[2 * i + 1]) << 32;
    // The result is smaller than 2m, so one subtraction suffices; if it does
    // not fit 192 bits, the subtraction wraps around to the correct value.
    if (t[6] != 0 || ge(r, m)) {
      uint64_t borrow = 0;
      for (int i = 0; i < 3; ++i) {
        const uint64_t d = r[i] - m[i];
        const uint64_t b0 = d > r[i];
        r[i] = d - borrow;
        borrow = b0 | (r[i] > d);
      }
    }
    return r;
  }

  // Returns b^n, where b and the result are in Montgomery form
  static words mont_pow(words b, uint64_t n) {
    // One in Montgomery form is 2^192 mod m = 2^192 - m
    words r{{1, 0, 0 - MWC_A2}};
    while (n != 0) {
      if (n & 1) r = mont_mul(r, b);
      n >>= 1;
      if (n != 0) b = mont_mul(b, b);
    }
    return r;
  }

  // Multiplies the state by r modulo m, where r is in Montgomery form.
  void do_jump(const words& r) {
    const words s = mont_mul(words{{x, get_y(), get_c()}}, r);
    set(s[0], s[1], s[2]);
  }

  /* 2^-(64 * 2^96) mod m in Montgomery form: equivalent to 2^96 calls to
   next(). */
  static words get_jump() {
    return words{{0xd5dcee5c378bf393ULL, 0x8d94dfcf75854216ULL, 0x81c99c98a1997735ULL}};
  }

  /* 2^-(64 * 2^144) mod m in Montgomery form: equivalent to 2^144 calls to
   next(). */
  static words get_long_jump() {
    return words{{0xe3e667e71da74e0bULL, 0xf8ca9909c5b2cb3aULL, 0x40fb51b058b57a01ULL}};
  }

public:
  inline static constexpr result_type min() {return 0;};
  inline static constexpr result_type max() {return UINT64_MAX;};

  mwc192x(result_type _seed = 0x85c6ea9eb065ebeeULL) {
    seed(_seed);
  }

  void seed(std::function<result_type(void)> rng) {
    const uint64_t _x = rng();
    const uint64_t _y = rng();
    // The value r used for c is read as a fixed-point fraction r / 2^64 in
    // [0..1) and multiplied by MWC_A2 - 2, the size of the range of valid
    // carries: c = 1 + (r * (MWC_A2 - 2) >> 64).
    uint64_t hi;
    mul_add(rng(), MWC_A2 - 2, 0, hi);
    set(_x, _y, 1 + hi);
  }

  void seed(result_type _seed) {
    seed(SplitMix(_seed));
  }

  result_type operator() () {
#if defined(__SIZEOF_INT128__)
    const uint64_t y = get_y(), c = get_c();
    yc = static_cast<uint128_t>(MWC_A2) * x + c;
    x = y;
    return y ^ c;
#else
    const uint64_t result = y ^ c;
    uint64_t hi;
    const uint64_t lo = mul_add(MWC_A2, x, c, hi);
    x = y;
    y = lo;
    c = hi;
    return result;
#endif
  }

  /* This is the jump function for the generator. It is equivalent
   to 2^96 calls to next(); it can be used to generate 2^95
   non-overlapping subsequences for parallel computations. jump(n)
   is equivalent to n calls to jump(), but it takes time logarithmic in n. */
  void jump() {
    do_jump(get_jump());
  }
  void jump(result_type n) {
    do_jump(mont_pow(get_jump(), n));
  }

  /* This is the long-jump function for the generator. It is equivalent to
   2^144 calls to next(); it can be used to generate 2^47 starting points,
   from each of which jump() will generate 2^48 non-overlapping
   subsequences for parallel distributed computations. long_jump(n)
   is equivalent to n calls to long_jump(), but it takes time logarithmic
   in n. */
  void long_jump() {
    do_jump(get_long_jump());
  }
  void long_jump(result_type n) {
    do_jump(mont_pow(get_long_jump(), n));
  }

  template< class CharT, class Traits >
  friend std::basic_ostream<CharT,Traits>&
  operator<<(std::basic_ostream<CharT,Traits>& ost, const mwc192x& e) {
    ost << e.x << ' ' << e.get_y() << ' ' << e.get_c() << ' ';
    return ost;
  }

  template< class CharT, class Traits >
  friend std::basic_istream<CharT,Traits>&
  operator>>(std::basic_istream<CharT,Traits>& ist, mwc192x& e) {
    uint64_t _x, _y, _c;
    ist >> _x >> std::ws >> _y >> std::ws >> _c >> std::ws;
    e.set(_x, _y, _c);
    return ist;
  }
};

}
#endif // MWC192X_H
