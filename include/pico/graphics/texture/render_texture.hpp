#pragma once

#include <pico/core/api.hpp>
#include <pico/core/geometry.hpp>
#include <pico/core/result.hpp>

#include <memory>
#include <string>
#include <string_view>

namespace nvrhi
{
class IDevice;
}

namespace pico
{

namespace detail
{
struct GpuTexture;
struct TextureAccess;
class TextureTable;
}

class PICO_API RenderTexture
{
public:
    ~RenderTexture();

    RenderTexture(const RenderTexture&) = delete;
    RenderTexture& operator=(const RenderTexture&) = delete;

    [[nodiscard]] std::string_view name() const noexcept { return name_; }
    [[nodiscard]] Size size() const noexcept { return size_; }

    [[nodiscard]] Result<> resize(Size size);

private:
    friend class Renderer;
    friend struct detail::TextureAccess;

    [[nodiscard]] static Result<std::shared_ptr<RenderTexture>> create(nvrhi::IDevice& device,
                                                                       detail::TextureTable& table, std::string name,
                                                                       Size size);
    RenderTexture(std::string name, nvrhi::IDevice& device, detail::TextureTable& table) noexcept;

    std::string name_;
    Size size_;
    nvrhi::IDevice& device_;
    detail::TextureTable& table_;
    std::unique_ptr<detail::GpuTexture> gpu_;
};

using RenderTextureRef = std::shared_ptr<RenderTexture>;

}
