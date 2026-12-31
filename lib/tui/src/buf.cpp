#include <cstddef>
#include <limits>
#include <new>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "../../common/gerrc.h"
#include "../tui.hpp"

using namespace gyr::tui;

[[nodiscard]] gyr::errc term::put(std::string_view str) {
    const std::size_t row = cur_.y();
    const std::size_t col = cur_.x();

    try {
        std::string nstr(str);

        if (nstr.empty()) {
            nstr = " ";
        }

        if (tbuf_.size() <= row) {
            tbuf_.resize(row + 1);
        }

        if (tbuf_[row].size() <= col) {
            tbuf_[row].resize(col + 1);
        }

        tbuf_[row][col] = std::move(nstr);

    } catch (const std::bad_alloc&) {
        return gyr::errc::out_of_memory;
    } catch (const std::length_error&) {
        return gyr::errc::overflow;
    }

    return gyr::errc::success;
}

[[nodiscard]] gyr::errc term::ins(std::string_view str) {
    const std::size_t row = cur_.y();
    const std::size_t col = cur_.x();

    if (col >
        static_cast<std::size_t>(std::numeric_limits<std::ptrdiff_t>::max())) {
        return gyr::errc::overflow;
    }

    try {
        std::string nstr(str);

        if (nstr.empty()) {
            nstr = " ";
        }

        if (tbuf_.size() <= row) {
            tbuf_.resize(row + 1);
        }

        auto& line = tbuf_[row];

        if (line.size() < col) {
            line.resize(col);
        }

        auto pos = line.begin() + static_cast<std::ptrdiff_t>(col);
        line.insert(pos, std::move(nstr));

    } catch (const std::bad_alloc&) {
        return gyr::errc::out_of_memory;
    } catch (const std::length_error&) {
        return gyr::errc::overflow;
    }

    return gyr::errc::success;
}
