#include <algorithm>
#include <cstddef>
#include <optional>
#include <utility>

#include "../../common/gerrc.h"
#include "../tui.hpp"

using namespace gyr::tui;

using pt = std::pair<std::ptrdiff_t, std::ptrdiff_t>;

[[nodiscard]] std::optional<pt> wrap(pt current, pt border_end) noexcept {
    if (border_end.first <= 0 || border_end.second <= 0) {
        return std::nullopt;
    }

    const auto wrap_axis = [](std::ptrdiff_t value,
                              std::ptrdiff_t end) noexcept {
        const auto r = value % end;
        return r > 0 ? r : r + end;
    };

    return pt{
        wrap_axis(current.first, border_end.first),
        wrap_axis(current.second, border_end.second)
    };
}

[[nodiscard]] std::optional<pt> clamp(pt current, pt border_end) noexcept {
    if (border_end.first <= 0 || border_end.second <= 0) {
        return std::nullopt;
    }

    constexpr std::ptrdiff_t min = 1;

    return pt{
        std::clamp(current.first, min, border_end.first),
        std::clamp(current.second, min, border_end.second)
    };
}
