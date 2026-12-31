#pragma once

#include <pico/graphics/shader/shader_reflection.hpp>
#include <pico/math/types.hpp>

namespace pico
{

template <class Derived> class UniformSetters
{
public:
    void set_float(StringId id, float value) { write(id, ShaderDataType::FLOAT, &value); }
    void set_vec2(StringId id, const Vec2& value) { write(id, ShaderDataType::FLOAT2, &value); }
    void set_vec3(StringId id, const Vec3& value) { write(id, ShaderDataType::FLOAT3, &value); }
    void set_vec4(StringId id, const Vec4& value) { write(id, ShaderDataType::FLOAT4, &value); }
    void set_int(StringId id, int value) { write(id, ShaderDataType::INT, &value); }
    void set_ivec2(StringId id, const IVec2& value) { write(id, ShaderDataType::INT2, &value); }
    void set_ivec3(StringId id, const IVec3& value) { write(id, ShaderDataType::INT3, &value); }
    void set_ivec4(StringId id, const IVec4& value) { write(id, ShaderDataType::INT4, &value); }
    void set_uint(StringId id, unsigned value) { write(id, ShaderDataType::UINT, &value); }
    void set_uvec2(StringId id, const UVec2& value) { write(id, ShaderDataType::UINT2, &value); }
    void set_uvec3(StringId id, const UVec3& value) { write(id, ShaderDataType::UINT3, &value); }
    void set_uvec4(StringId id, const UVec4& value) { write(id, ShaderDataType::UINT4, &value); }
    void set_mat3(StringId id, const Mat3& value) { write(id, ShaderDataType::FLOAT3X3, &value); }
    void set_mat4(StringId id, const Mat4& value) { write(id, ShaderDataType::FLOAT4X4, &value); }

protected:
    UniformSetters() = default;

private:
    void write(StringId id, ShaderDataType type, const void* value)
    {
        static_cast<Derived&>(*this).set_uniform(id, type, value);
    }
};

}
