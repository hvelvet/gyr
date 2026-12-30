#ifndef GYR_LIB_GERRNO_H
#define GYR_LIB_GERRNO_H

#if defined(__cplusplus) && __cplusplus >= 201103L

#include <cstdint>

namespace gyr {
enum class [[nodiscard]] errc : std::uint8_t
{
    success = 0,

    unknown,
    out_of_bounds,
    invalid_argument,
    invalid_state
};

} // namespace gyr

#else

#include <stdint.h>

typedef uint8_t gyr_errc_t;

enum
{
    g_success = 0,

    g_unknown,
    g_out_of_bounds,
    g_invalid_argument,
    g_invalid_state
};

#endif

#endif
