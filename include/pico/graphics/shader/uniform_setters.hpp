#pragma once

#include <pico/graphics/shader/shader_reflection.hpp>
#include <pico/math/types.hpp>

#include <string_view>

namespace pico
{

template <class Derived> class UniformSetters
{
public:
    void set_float(std::string_view name, float value) { write(name, ShaderDataType::FLOAT, &value); }
    void set_vec2(std::string_view name, const Vec2& value) { write(name, ShaderDataType::FLOAT2, &value); }
    void set_vec3(std::string_view name, const Vec3& value) { write(name, ShaderDataType::FLOAT3, &value); }
    void set_vec4(std::string_view name, const Vec4& value) { write(name, ShaderDataType::FLOAT4, &value); }
    void set_int(std::string_view name, int value) { write(name, ShaderDataType::INT, &value); }
    void set_ivec2(std::string_view name, const IVec2& value) { write(name, ShaderDataType::INT2, &value); }
    void set_ivec3(std::string_view name, const IVec3& value) { write(name, ShaderDataType::INT3, &value); }
    void set_ivec4(std::string_view name, const IVec4& value) { write(name, ShaderDataType::INT4, &value); }
    void set_uint(std::string_view name, unsigned value) { write(name, ShaderDataType::UINT, &value); }
    void set_uvec2(std::string_view name, const UVec2& value) { write(name, ShaderDataType::UINT2, &value); }
    void set_uvec3(std::string_view name, const UVec3& value) { write(name, ShaderDataType::UINT3, &value); }
    void set_uvec4(std::string_view name, const UVec4& value) { write(name, ShaderDataType::UINT4, &value); }
    void set_mat3(std::string_view name, const Mat3& value) { write(name, ShaderDataType::FLOAT3X3, &value); }
    void set_mat4(std::string_view name, const Mat4& value) { write(name, ShaderDataType::FLOAT4X4, &value); }

protected:
    UniformSetters() = default;

private:
    void write(std::string_view name, ShaderDataType type, const void* value)
    {
        static_cast<Derived&>(*this).set_uniform(name, type, value);
    }
};

}
