#ifndef GYR_TUI_HPP
#define GYR_TUI_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "../common/gerrc.h"

namespace gyr::tui {
using pt = std::pair<std::ptrdiff_t, std::ptrdiff_t>;

enum class mvidr : std::uint8_t
{
    U,
    D,
    L,
    R
};

class term
{
  public:
    static term& obj() noexcept {
        static term obj;
        return obj;
    }

    [[nodiscard]] gyr::errc resize();
    [[nodiscard]] gyr::errc render();

    [[nodiscard]] gyr::errc put(std::string_view str);

    [[nodiscard]] gyr::errc ins(std::string_view str);

    [[nodiscard]]
    constexpr gyr::errc move_rel(mvidr dir, std::size_t step) noexcept;
    [[nodiscard]]
    constexpr gyr::errc move_rel_clamped(mvidr dir, std::size_t step) noexcept;
    [[nodiscard]]
    constexpr gyr::errc move_rel_wrapped(mvidr dir, std::size_t step) noexcept;

    [[nodiscard]] gyr::errc move_abs(std::size_t x, std::size_t y) noexcept;
    [[nodiscard]] gyr::errc
    move_abs_clamped(std::size_t x, std::size_t y) noexcept;
    [[nodiscard]] gyr::errc
    move_abs_wrapped(std::size_t x, std::size_t y) noexcept;

    term(const term&)            = delete;
    term& operator=(const term&) = delete;
    term(term&&)                 = delete;
    term& operator=(term&&)      = delete;

  private:
    class tcur
    {
      public:
        constexpr void set(std::size_t x, std::size_t y) noexcept {
            x_ = x == 0 ? 1 : x;
            y_ = y == 0 ? 1 : y;
        }

        [[nodiscard]] constexpr std::size_t x() const noexcept {
            return x_;
        }

        [[nodiscard]] constexpr std::size_t y() const noexcept {
            return y_;
        }

      private:
        std::size_t x_{1};
        std::size_t y_{1};
    };

    std::vector<std::vector<std::string>> tbuf_;
    std::string out_;

    std::size_t rows_{};
    std::size_t cols_{};

    tcur cur_;

    std::size_t w_{80};
    std::size_t h_{24};

    pt border_end_;

    term()  = default;
    ~term() = default;
};
} // namespace gyr::tui

#endif
