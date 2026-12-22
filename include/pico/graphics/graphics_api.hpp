#pragma once

#include <optional>
#include <string_view>

namespace pico
{

enum class GraphicsApi
{
    D3D12,
    VULKAN,
};

[[nodiscard]] constexpr std::string_view to_string(GraphicsApi api) noexcept
{
    return api == GraphicsApi::D3D12 ? "d3d12" : "vulkan";
}

[[nodiscard]] constexpr std::string_view display_name(GraphicsApi api) noexcept
{
    return api == GraphicsApi::D3D12 ? "D3D12" : "Vulkan";
}

[[nodiscard]] constexpr std::optional<GraphicsApi> graphics_api_from_option(std::string_view option) noexcept
{
    if (option == "--d3d12")
    {
        return GraphicsApi::D3D12;
    }
    if (option == "--vulkan")
    {
        return GraphicsApi::VULKAN;
    }
    return std::nullopt;
}

#if defined(_WIN32)
inline constexpr GraphicsApi DEFAULT_GRAPHICS_API = GraphicsApi::D3D12;
#else
inline constexpr GraphicsApi DEFAULT_GRAPHICS_API = GraphicsApi::VULKAN;
#endif

}
