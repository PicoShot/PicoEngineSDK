#pragma once

#include <cstddef>
#include <cstdint>

namespace pico
{

// clang-format off
enum class Key : std::uint16_t
{
    UNKNOWN = 0,

    A = 4, B, C, D, E, F, G, H, I, J, K, L, M,
    N, O, P, Q, R, S, T, U, V, W, X, Y, Z,

    DIGIT_1 = 30, DIGIT_2, DIGIT_3, DIGIT_4, DIGIT_5,
    DIGIT_6, DIGIT_7, DIGIT_8, DIGIT_9, DIGIT_0,

    ENTER = 40,
    ESCAPE,
    BACKSPACE,
    TAB,
    SPACE,
    MINUS,
    EQUALS,
    LEFT_BRACKET,
    RIGHT_BRACKET,
    BACKSLASH,
    NON_US_HASH,
    SEMICOLON,
    APOSTROPHE,
    GRAVE,
    COMMA,
    PERIOD,
    SLASH,
    CAPS_LOCK,

    F1 = 58, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,

    PRINT_SCREEN = 70,
    SCROLL_LOCK,
    PAUSE,
    INSERT,
    HOME,
    PAGE_UP,
    DEL,
    END,
    PAGE_DOWN,
    RIGHT,
    LEFT,
    DOWN,
    UP,

    NUM_LOCK = 83,
    NUMPAD_DIVIDE,
    NUMPAD_MULTIPLY,
    NUMPAD_MINUS,
    NUMPAD_PLUS,
    NUMPAD_ENTER,
    NUMPAD_1, NUMPAD_2, NUMPAD_3, NUMPAD_4, NUMPAD_5,
    NUMPAD_6, NUMPAD_7, NUMPAD_8, NUMPAD_9, NUMPAD_0,
    NUMPAD_PERIOD,

    NON_US_BACKSLASH = 100,
    APPLICATION,

    F13 = 104, F14, F15, F16, F17, F18, F19, F20, F21, F22, F23, F24,

    LEFT_CTRL = 224,
    LEFT_SHIFT,
    LEFT_ALT,
    LEFT_SUPER,
    RIGHT_CTRL,
    RIGHT_SHIFT,
    RIGHT_ALT,
    RIGHT_SUPER,
};
// clang-format on

inline constexpr std::size_t KEY_COUNT = 512;

}
