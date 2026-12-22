#pragma once
#include <pico/gui/core/types.hpp>
namespace pico::gui
{
enum class Window
{
    None = 0,
    NoScrollbar = 1,
    NoScrollWithMouse = 2
};
constexpr Window operator|(Window a, Window b)
{
    return static_cast<Window>(static_cast<int>(a) | static_cast<int>(b));
}
constexpr Window& operator|=(Window& a, Window b)
{
    return a = a | b;
}
enum class Table
{
    None = 0,
    RowBg = 1,
    BordersInnerV = 2,
    Resizable = 4,
    SizingStretchProp = 8,
    ScrollY = 16,
    ScrollX = 32,
    Sortable = 64,
    Reorderable = 128,
    Hideable = 256
};
constexpr Table operator|(Table a, Table b)
{
    return static_cast<Table>(static_cast<int>(a) | static_cast<int>(b));
}
constexpr Table& operator|=(Table& a, Table b)
{
    return a = a | b;
}
enum class Column
{
    None = 0,
    WidthStretch = 1,
    WidthFixed = 2,
    PreferSortAscending = 4,
    PreferSortDescending = 8,
    DefaultSort = 16
};
constexpr Column operator|(Column a, Column b)
{
    return static_cast<Column>(static_cast<int>(a) | static_cast<int>(b));
}
constexpr Column& operator|=(Column& a, Column b)
{
    return a = a | b;
}
enum class Tree
{
    None = 0,
    Leaf = 1,
    NoTreePushOnOpen = 2,
    SpanAvailWidth = 4,
    OpenOnArrow = 8,
    Selected = 16,
    DefaultOpen = 32
};
constexpr Tree operator|(Tree a, Tree b)
{
    return static_cast<Tree>(static_cast<int>(a) | static_cast<int>(b));
}
constexpr Tree& operator|=(Tree& a, Tree b)
{
    return a = a | b;
}
enum class Slider
{
    None = 0,
    AlwaysClamp = 1
};
constexpr Slider operator|(Slider a, Slider b)
{
    return static_cast<Slider>(static_cast<int>(a) | static_cast<int>(b));
}
constexpr Slider& operator|=(Slider& a, Slider b)
{
    return a = a | b;
}
enum class Hover
{
    None = 0,
    AllowWhenDisabled = 1
};
constexpr Hover operator|(Hover a, Hover b)
{
    return static_cast<Hover>(static_cast<int>(a) | static_cast<int>(b));
}
constexpr Hover& operator|=(Hover& a, Hover b)
{
    return a = a | b;
}
enum class Button
{
    None = 0,
    MouseButtonLeft = 1,
    MouseButtonRight = 2
};
constexpr Button operator|(Button a, Button b)
{
    return static_cast<Button>(static_cast<int>(a) | static_cast<int>(b));
}
constexpr Button& operator|=(Button& a, Button b)
{
    return a = a | b;
}
enum class ColorEdit
{
    None = 0,
    Float = 1,
    HDR = 2
};
constexpr ColorEdit operator|(ColorEdit a, ColorEdit b)
{
    return static_cast<ColorEdit>(static_cast<int>(a) | static_cast<int>(b));
}
constexpr ColorEdit& operator|=(ColorEdit& a, ColorEdit b)
{
    return a = a | b;
}
enum class Style
{
    WindowPadding
};
enum class Key
{
    F1,
    Enter,
    KeypadEnter
};
enum class Color
{
    Button,
    CheckMark,
    FrameBg,
    PlotLines,
    PlotLinesHovered
};
enum class Scalar
{
    U32,
    Float
};
enum class Direction
{
    Left,
    Right,
    Down,
    Up
};
}
