#include <algorithm>
#include <cerrno>
#include <cstddef>
#include <iterator>
#include <new>
#include <string>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <unistd.h>
#include <utf8cpp/utf8.h>
#include <utility>

#include "../tui.hpp"

using namespace gyr::tui;

void term::resize() {
    std::pair<std::size_t, std::size_t> ts = term::term_size();

    w_ = ts.first;
    h_ = ts.second;
    cur_.set(std::min(cur_.x(), w_), std::min(cur_.y(), h_));
}

// NOTE: Not yet optimized as it redraws the full screen and allocates on every
// call. And UTF-8 support is limited due to missing display width
// implementation.
void term::render() {
    if (w_ == 0 || h_ == 0 || tbuf.size() != rows_ * cols_) {
        return;
    }

    const std::size_t visible_rows = std::min(rows_, h_);
    const std::size_t visible_cols = std::min(cols_, w_);
    std::string out;

    try {
        for (std::size_t row = 0; row < h_; ++row) {
            out += "\x1b[";
            out += std::to_string(row + 1);
            out += ";1H";

            const std::size_t used = row < visible_rows ? visible_cols : 0;

            for (std::size_t col = 0; col < used; ++col) {
                const char32_t ch = tbuf[(row * cols_) + col].ch;

                const bool control   = ch < U' ' || (ch >= 0x7F && ch <= 0x9F);
                const bool surrogate = ch >= 0xD800 && ch <= 0xDFFF;
                const bool invalid   = surrogate || ch > 0x10FFFF;

                utf8::unchecked::append(
                    control || invalid ? U' ' : ch,
                    std::back_inserter(out)
                );
            }

            out.append(w_ - used, ' ');
        }
    } catch (const std::bad_alloc&) {
        return;
    }

    std::size_t sent = 0;

    while (sent < out.size()) {
        const ssize_t n =
            ::write(STDOUT_FILENO, out.data() + sent, out.size() - sent);

        if (n > 0) {
            sent += static_cast<std::size_t>(n);
        }
        else if (n != -1 || errno != EINTR) {
            return;
        }
    }
}
