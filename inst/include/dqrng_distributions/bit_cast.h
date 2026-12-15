// Use this header until we can move to C++20 as default
#ifndef DQRNG_DISTRIBUTION_BIT_CAST_H
#define DQRNG_DISTRIBUTION_BIT_CAST_H 1

#if __has_include(<bit>)
#include <bit>
#endif

#if defined(__cpp_lib_bit_cast) && (__cpp_lib_bit_cast >=	201806L)
using std::bit_cast;
#else
#include <type_traits>
#include <cstring>
// example implementation from C++ standard
template<class To, class From>
std::enable_if_t<
    sizeof(To) == sizeof(From) &&
    std::is_trivially_copyable_v<From> &&
    std::is_trivially_copyable_v<To>,
    To>
// constexpr support needs compiler magic
bit_cast(const From& src) noexcept
{
    static_assert(std::is_trivially_constructible_v<To>,
        "This implementation additionally requires "
        "destination type to be trivially constructible");

    To dst;
    std::memcpy(&dst, &src, sizeof(To));
    return dst;
}
#endif
#endif // DQRNG_DISTRIBUTION_BIT_CAST_H
