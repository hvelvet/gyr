#include <algorithm>
#include <cstddef>
#include <new>
#include <utf8cpp/utf8.h>
#include <utility>
#include <vector>

#include "../../common/gerrc.h"
#include "../tui.hpp"

using namespace gyr::tui;

gyr::errc term::put(tcell cell, std::pair<std::size_t, std::size_t> loc) {
    const auto [row, col]       = loc;
    const std::size_t max_cells = tbuf.max_size();

    if (row >= max_cells || col >= max_cells) {
        return gyr::errc::out_of_bounds;
    }

    const std::size_t new_rows = std::max(rows_, row + 1);
    const std::size_t new_cols = std::max(cols_, col + 1);

    if (new_rows > max_cells / new_cols) {
        return gyr::errc::overflow;
    }

    try {
        const tcell blank{U' '};

        if (new_cols != cols_) {
            std::vector<tcell> resized(new_rows * new_cols, blank);
            for (std::size_t r = 0; r < rows_; ++r) {
                std::copy_n(
                    tbuf.begin() + static_cast<std::ptrdiff_t>(r * cols_),
                    cols_,
                    resized.begin() + static_cast<std::ptrdiff_t>(r * new_cols)
                );
            }
            tbuf.swap(resized);
        }
        else if (new_rows != rows_) {
            tbuf.resize(new_rows * new_cols, blank);
        }
    } catch (const std::bad_alloc&) {
        return gyr::errc::out_of_memory;
    }

    rows_                   = new_rows;
    cols_                   = new_cols;
    tbuf[row * cols_ + col] = cell;
    return gyr::errc{};
}

gyr::errc term::put(tcell cell) {
    if (cur_.x() > w_ || cur_.y() > h_) {
        return gyr::errc::invalid_state;
    }

    return put(cell, {cur_.y() - 1, cur_.x() - 1});
}

gyr::errc term::put(char32_t ch, std::pair<std::size_t, std::size_t> loc) {
    tcell cell{};
    cell.ch = ch;
    return put(cell, loc);
}

gyr::errc term::put(char32_t ch) {
    tcell cell{};
    cell.ch = ch;
    return put(cell);
}
