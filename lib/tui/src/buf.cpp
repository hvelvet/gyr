#include <cstddef>
#include <sys/ioctl.h>
#include <unistd.h>
#include <utility>

#include "../../common/gerrc.h"
#include "../tui.hpp"

using namespace gyr::tui;

gyr::errc term::put(tcell cell, std::pair<std::size_t, std::size_t> loc) {
    // TODO: add implementation
}
