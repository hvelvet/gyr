#include <cstddef>
#include <utf8cpp/utf8.h>
#include <utility>
#include <vector>

#include "../../common/gerrc.h"
#include "../tui.hpp"

using namespace gyr::tui;

gyr::errc term::put(tcell cell, std::pair<std::size_t, std::size_t> loc) {
    const auto [row, col] = loc;

    if (row >= tbuf.max_size() || col >= std::vector<tcell>{}.max_size()) {
        return gyr::errc::out_of_bounds;
    }

    if (row >= tbuf.size()) {
        tbuf.resize(row + 1);
    }

    auto& line = tbuf[row];
    if (col >= line.size()) {
        line.resize(col + 1, tcell{U' '});
    }

    line[col] = cell;
    return gyr::errc{};
}
