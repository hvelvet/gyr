#include <algorithm>
#include <cstddef>

#include "../../common/gerrc.h"
#include "../tui.hpp"

using namespace gyr;
using namespace gyr::tui;

[[nodiscard]]
constexpr errc term::move_rel(mvidr dir, std::size_t step) noexcept {
    std::size_t x = cur.x();
    std::size_t y = cur.y();

    if (x == 0 || y == 0 || x > w || y > h) {
        return errc::invalid_state;
    }

    switch (dir) {
        case mvidr::U:
            if (step >= y) {
                return errc::out_of_bounds;
            }
            y -= step;
            break;

        case mvidr::D:
            if (step > h - y) {
                return errc::out_of_bounds;
            }
            y += step;
            break;

        case mvidr::L:
            if (step >= x) {
                return errc::out_of_bounds;
            }
            x -= step;
            break;

        case mvidr::R:
            if (step > w - x) {
                return errc::out_of_bounds;
            }
            x += step;
            break;

        default:
            return errc::invalid_argument;
    }

    cur.set(x, y);

    return errc::success;
}

constexpr errc term::move_rel_clamped(mvidr dir, std::size_t step) noexcept {
    std::size_t x = cur.x();
    std::size_t y = cur.y();

    if (x == 0 || y == 0 || x > w || y > h) {
        return errc::invalid_state;
    }

    switch (dir) {
        case mvidr::U:
            y -= std::min(step, y - 1);
            break;
        case mvidr::D:
            y += std::min(step, h - y);
            break;
        case mvidr::L:
            x -= std::min(step, x - 1);
            break;
        case mvidr::R:
            x += std::min(step, w - x);
            break;
        default:
            return errc::invalid_argument;
    }

    cur.set(x, y);

    return errc::success;
}

constexpr errc term::move_rel_wrapped(mvidr dir, std::size_t step) noexcept {
    std::size_t x = cur.x();
    std::size_t y = cur.y();

    if (x == 0 || y == 0 || x > w || y > h) {
        return errc::invalid_state;
    }

    switch (dir) {
        case mvidr::U:
            y = ((y - 1 + h - (step % h)) % h) + 1;
            break;
        case mvidr::D:
            y = ((y - 1 + (step % h)) % h) + 1;
            break;
        case mvidr::L:
            x = ((x - 1 + w - (step % w)) % w) + 1;
            break;
        case mvidr::R:
            x = ((x - 1 + (step % w)) % w) + 1;
            break;
        default:
            return errc::invalid_argument;
    }

    cur.set(x, y);

    return errc::success;
}

constexpr errc term::move_abs(std::size_t x, std::size_t y) noexcept {
    if (x == 0 || y == 0 || x > w || y > h) {
        return errc::out_of_bounds;
    }

    cur.set(x, y);
    return errc::success;
}

constexpr errc term::move_abs_clamped(std::size_t x, std::size_t y) noexcept {
    if ((w == 0) || (h == 0)) {
        return errc::invalid_state;
    }

    cur.set(std::clamp<std::size_t>(x, 1, w), std::clamp<std::size_t>(y, 1, h));

    return errc::success;
}

constexpr errc term::move_abs_wrapped(std::size_t x, std::size_t y) noexcept {
    if ((w == 0) || (h == 0)) {
        return errc::invalid_state;
    }

    const std::size_t wx = (x == 0) ? w : (((x - 1) % w) + 1);
    const std::size_t wy = (y == 0) ? h : (((y - 1) % h) + 1);

    cur.set(wx, wy);

    return errc::success;
}
