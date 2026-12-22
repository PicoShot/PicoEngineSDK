#pragma once

namespace pico::reflect
{

template <class T> struct TypeTag
{
    using type = T;
};

template <class T> inline constexpr TypeTag<T> type_tag{};

}
