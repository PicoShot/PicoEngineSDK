#pragma once

#include <cstdint>

namespace pico::reflect
{

enum class FieldKind : std::uint8_t
{
    BOOL,
    INT32,
    UINT32,
    FLOAT,
    VEC2,
    VEC3,
    VEC4,
    QUAT,
    STRING,
    ENUM,
    ASSET,
    ENTITY,
    OBJECT,
};

}
