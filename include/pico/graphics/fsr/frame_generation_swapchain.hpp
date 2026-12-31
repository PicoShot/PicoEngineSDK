#pragma once

#include <cstdint>

struct FfxApiResource;

namespace nvrhi
{
class ICommandList;
class ITexture;
}

namespace pico::detail
{

class FrameGenerationSwapchain
{
public:
    virtual ~FrameGenerationSwapchain() = default;

    [[nodiscard]] virtual void* native_swapchain() const noexcept = 0;
    [[nodiscard]] virtual bool can_generate_asynchronously() const noexcept = 0;
    virtual void show_interface(const FfxApiResource& interface_layer) = 0;
    virtual void give_interface(nvrhi::ICommandList&, nvrhi::ITexture&) const {}
    virtual void take_interface_back(nvrhi::ICommandList&, nvrhi::ITexture&) const {}
    virtual void expect_displayed_frames(std::uint32_t) {}
    virtual void wait_for_presents() = 0;
    [[nodiscard]] virtual std::uint64_t memory_bytes() const = 0;
};

}
