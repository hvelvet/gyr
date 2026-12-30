#include <cstddef>
#include <sys/ioctl.h>
#include <unistd.h>
#include <utility>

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
