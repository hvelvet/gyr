#ifndef GYR_TUI_HPP
#define GYR_TUI_HPP

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <utility>
#include <variant>
#include <vector>

#include "../common/gerrc.h"

namespace gyr::tui {
enum class mvidr : std::uint8_t
{
    U,
    D,
    L,
    R
};

struct ins_res
{
    gyr::errc errc;
    std::variant<std::monostate, char32_t, std::u32string> discarded;
    std::optional<std::size_t> discarded_idx;
};

struct tcell
{
    char32_t ch = U'\0';
};

class term
{
  public:
    static term& obj() noexcept {
        static term obj;
        return obj;
    }

    void resize();
    void render();

    gyr::errc put(tcell cell, std::pair<std::size_t, std::size_t> loc);
    gyr::errc put(tcell cell);
    gyr::errc put(char32_t ch, std::pair<std::size_t, std::size_t> loc);
    gyr::errc put(char32_t ch);

    ins_res ins(tcell cell, std::pair<std::size_t, std::size_t> loc);
    ins_res ins(tcell cell);
    ins_res ins(char32_t ch, std::pair<std::size_t, std::size_t> loc);
    ins_res ins(char32_t ch);

    [[nodiscard]]
    constexpr gyr::errc move_rel(mvidr dir, std::size_t step) noexcept;

    [[nodiscard]]
    constexpr gyr::errc move_rel_clamped(mvidr dir, std::size_t step) noexcept;

    [[nodiscard]]
    constexpr gyr::errc move_rel_wrapped(mvidr dir, std::size_t step) noexcept;

    [[nodiscard]]
    constexpr gyr::errc move_abs(std::size_t x, std::size_t y) noexcept;

    [[nodiscard]]
    constexpr gyr::errc move_abs_clamped(std::size_t x, std::size_t y) noexcept;

    [[nodiscard]]
    constexpr gyr::errc move_abs_wrapped(std::size_t x, std::size_t y) noexcept;

    term(const term&)            = delete;
    term& operator=(const term&) = delete;
    term(term&&)                 = delete;
    term& operator=(term&&)      = delete;

  private:
    [[nodiscard]] static std::pair<std::size_t, std::size_t>
    term_size() noexcept;
    [[nodiscard]] gyr::errc buf_resize(std::size_t rows, std::size_t cols);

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

    std::vector<tcell> tbuf;
    std::size_t rows_{};
    std::size_t cols_{};

    tcur cur_;

    std::size_t w_{80};
    std::size_t h_{24};

    term()  = default;
    ~term() = default;
};
} // namespace gyr::tui

#endif
