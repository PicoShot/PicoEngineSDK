#pragma once

#include <array>
#include <cstddef>
#include <memory>

struct SDL_Cursor;

namespace pico::detail
{

class SystemCursors
{
public:
    SystemCursors() = default;
    ~SystemCursors();

    SystemCursors(const SystemCursors&) = delete;
    SystemCursors& operator=(const SystemCursors&) = delete;

    void show(int gui_cursor);
    void show_arrow();

private:
    static constexpr std::size_t CURSOR_COUNT = 11;

    struct Destroy
    {
        void operator()(SDL_Cursor* cursor) const noexcept;
    };

    std::array<std::unique_ptr<SDL_Cursor, Destroy>, CURSOR_COUNT> cursors_;
    std::size_t shown_ = 0;
};

}
