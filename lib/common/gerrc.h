#ifndef GYR_LIB_GERRNO_H
#define GYR_LIB_GERRNO_H

#if defined(__cplusplus) && __cplusplus >= 201103L

#include <cstdint>

namespace gyr {
enum class [[nodiscard]] errc : std::uint8_t
{
    SUCCESS = 0,

    ERR_UNKNOWN,
    ERR_OOB,
    ERR_INVARG,
    ERR_INVSTATE
};

} // namespace gyr

#else

#include <stdint.h>

typedef uint8_t gyr_errc_t;

enum
{
    G_SUCCESS = 0,

    G_ERR_UNKNOWN
};

#endif

#endif
