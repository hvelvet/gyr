#include <algorithm>
#include <cstddef>
#include <iterator>
#include <optional>
#include <utf8cpp/utf8.h>
#include <utility>
#include <vector>

#include "../../common/gerrc.h"
#include "../tui.hpp"

using namespace gyr::tui;

gyr::errc term::put(tcell cell, std::pair<std::size_t, std::size_t> loc) {
    const auto [row, col] = loc;

    if (row >= tbuf.max_size() || col >= tbuf.max_size()) {
        return gyr::errc::out_of_bounds;
    }

    if (row >= rows_ || col >= cols_) {
        const gyr::errc err =
            buf_resize(std::max(rows_, row + 1), std::max(cols_, col + 1));

        if (err != gyr::errc::success) {
            return err;
        }
    }

    tbuf[(row * cols_) + col] = cell;
    return gyr::errc::success;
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

ins_res term::ins(tcell cell, std::pair<std::size_t, std::size_t> loc) {
    const auto [row, col] = loc;

    if (row >= tbuf.max_size() || col >= tbuf.max_size()) {
        return {gyr::errc::out_of_bounds, {}, std::nullopt};
    }

    if (row >= rows_ || col >= cols_) {
        const gyr::errc err =
            buf_resize(std::max(rows_, row + 1), std::max(cols_, col + 1));

        if (err != gyr::errc::success) {
            return {err, {}, std::nullopt};
        }
    }

    const auto line  = tbuf.begin() + static_cast<std::ptrdiff_t>(row * cols_);
    const auto first = line + static_cast<std::ptrdiff_t>(col);
    const auto last  = line + static_cast<std::ptrdiff_t>(cols_);

    const char32_t pushed = std::prev(last)->ch;

    std::move_backward(first, std::prev(last), last);
    *first = cell;

    if (pushed == U' ') {
        return {gyr::errc::success, {}, std::nullopt};
    }

    return {gyr::errc::success, pushed, cols_ - 1};
}

ins_res term::ins(tcell cell) {
    if (cur_.x() > w_ || cur_.y() > h_) {
        return {gyr::errc::invalid_state, {}, std::nullopt};
    }

    return ins(cell, {cur_.y() - 1, cur_.x() - 1});
}

ins_res term::ins(char32_t ch, std::pair<std::size_t, std::size_t> loc) {
    tcell cell{};
    cell.ch = ch;
    return ins(cell, loc);
}

ins_res term::ins(char32_t ch) {
    tcell cell{};
    cell.ch = ch;
    return ins(cell);
}
