#include <algorithm>
#include <cstddef>
#include <new>
#include <sys/ioctl.h>
#include <unistd.h>
#include <utility>
#include <vector>

#include "../tui.hpp"

using namespace gyr::tui;

[[nodiscard]]
std::pair<std::size_t, std::size_t> term::term_size() noexcept {
    winsize ws{};

    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1) {
        return {};
    }

    if (ws.ws_col == 0 || ws.ws_row == 0) {
        return {};
    }

    return {ws.ws_col, ws.ws_row};
}

[[nodiscard]] gyr::errc term::buf_resize(std::size_t rows, std::size_t cols) {
    const std::size_t max_cells = tbuf.max_size();

    if (rows > max_cells || cols > max_cells ||
        (cols != 0 && rows > max_cells / cols)) {
        return gyr::errc::overflow;
    }

    try {
        tcell blank{};
        blank.ch = U' ';

        if (cols == cols_) {
            tbuf.resize(rows * cols, blank);
        }
        else {
            std::vector<tcell> resized(rows * cols, blank);
            const std::size_t keep_rows = std::min(rows_, rows);
            const std::size_t keep_cols = std::min(cols_, cols);

            for (std::size_t row = 0; row < keep_rows; ++row) {
                std::copy_n(
                    tbuf.begin() + static_cast<std::ptrdiff_t>(row * cols_),
                    keep_cols,
                    resized.begin() + static_cast<std::ptrdiff_t>(row * cols)
                );
            }
            tbuf.swap(resized);
        }
    } catch (const std::bad_alloc&) {
        return gyr::errc::out_of_memory;
    }

    rows_ = rows;
    cols_ = cols;
    return gyr::errc::success;
}
