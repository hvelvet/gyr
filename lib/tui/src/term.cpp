#include <algorithm>
#include <cstddef>
#include <sys/ioctl.h>
#include <unistd.h>
#include <utility>

#include "../tui.hpp"

using namespace gyr::tui;

void term::resize() {
    std::pair<std::size_t, std::size_t> ts = term::term_size();

    w_ = ts.first;
    h_ = ts.second;
    cur_.set(std::min(cur_.x(), w_), std::min(cur_.y(), h_));
}
