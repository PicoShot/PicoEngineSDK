#pragma once

#include <pico/core/api.hpp>
#include <pico/core/hash.hpp>
#include <pico/core/linear_arena.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/render_graph/render_graph_types.hpp>
#include <pico/profiling/zone_site.hpp>

#include <array>
#include <span>
#include <source_location>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

namespace nvrhi
{
class IBuffer;
class ICommandList;
class ITexture;
}

namespace pico
{

class RenderGraph;
class RgPassContext;

namespace detail
{
struct RgResources;
}

class PICO_API RgBuilder
{
public:
    [[nodiscard]] RgTexture create_texture(const RgTextureDesc& desc);
    [[nodiscard]] RgBuffer create_buffer(const RgBufferDesc& desc);
    RgTexture bind_texture(StringId id, RgTexture texture);
    RgTexture bind_texture_mip(StringId id, RgTexture texture, std::uint32_t mip);
    RgTexture bind_rw_texture(StringId id, RgTexture texture, std::uint32_t mip = 0);
    void bind_sampler(StringId id, SamplerType sampler);
    RgBuffer bind_buffer(StringId id, RgBuffer buffer);
    RgBuffer bind_rw_buffer(StringId id, RgBuffer buffer);
    void read(RgTexture texture);
    void write(RgTexture texture);
    void read(RgBuffer buffer);
    void write(RgBuffer buffer);
    void set_color_target(std::uint32_t slot, RgTexture target, RgLoadOp load = RgLoadOp::LOAD,
                          const Vec4& clear_color = {0.0f, 0.0f, 0.0f, 1.0f});
    void set_depth_target(RgTexture target, RgLoadOp load = RgLoadOp::LOAD, float clear_depth = 0.0f);
    void set_read_only_depth_target(RgTexture target);
    void set_side_effect() noexcept;
    void set_draw_group(RgDrawGroup group) noexcept;
    void set_records_outside_graph() noexcept;

private:
    friend class RenderGraph;
    RgBuilder(RenderGraph& graph, std::uint32_t pass) noexcept : graph_(graph), pass_(pass) {}

    RenderGraph& graph_;
    std::uint32_t pass_;
};

class PICO_API RenderGraph
{
public:
    enum class ResourceKind : std::uint8_t
    {
        TEXTURE,
        BUFFER,
    };

    struct Access
    {
        ResourceKind kind = ResourceKind::TEXTURE;
        std::uint32_t index = RG_INVALID_INDEX;
        bool read = false;
        bool write = false;
    };

    RenderGraph();
    ~RenderGraph();

    RenderGraph(const RenderGraph&) = delete;
    RenderGraph& operator=(const RenderGraph&) = delete;

    void reset() noexcept;

    [[nodiscard]] RgTexture create_texture(const RgTextureDesc& desc);
    [[nodiscard]] RgTexture import_texture(nvrhi::ITexture& texture, const RgTextureDesc& desc);
    [[nodiscard]] RgBuffer create_buffer(const RgBufferDesc& desc);
    [[nodiscard]] RgBuffer import_buffer(nvrhi::IBuffer& buffer, const RgBufferDesc& desc);

    template <class Setup, class Execute>
    RgPassId add_pass(const char* name, Setup&& setup, Execute&& execute,
                      std::source_location location = std::source_location::current());

    [[nodiscard]] Result<> compile();
    [[nodiscard]] Result<> execute(detail::RgResources& resources);

    [[nodiscard]] std::span<const Access> pass_accesses(RgPassId pass) const noexcept
    {
        return accesses(passes_[pass.index]);
    }
    [[nodiscard]] std::size_t pass_count() const noexcept { return pass_count_; }
    [[nodiscard]] const char* pass_name(RgPassId pass) const noexcept { return passes_[pass.index].name; }
    [[nodiscard]] bool is_culled(RgPassId pass) const noexcept { return passes_[pass.index].culled; }
    [[nodiscard]] std::size_t texture_count() const noexcept { return textures_.size(); }
    [[nodiscard]] const RgTextureDesc& desc(RgTexture texture) const noexcept { return textures_[texture.index].desc; }
    [[nodiscard]] bool is_imported(RgTexture texture) const noexcept { return textures_[texture.index].imported; }
    [[nodiscard]] std::size_t buffer_count() const noexcept { return buffers_.size(); }
    [[nodiscard]] const RgBufferDesc& desc(RgBuffer buffer) const noexcept { return buffers_[buffer.index].desc; }
    [[nodiscard]] bool is_imported(RgBuffer buffer) const noexcept { return buffers_[buffer.index].imported; }
    [[nodiscard]] RgLifetime lifetime(RgTexture texture) const noexcept { return textures_[texture.index].lifetime; }
    [[nodiscard]] RgLifetime lifetime(RgBuffer buffer) const noexcept { return buffers_[buffer.index].lifetime; }
    [[nodiscard]] std::uint32_t physical_slot(RgTexture texture) const noexcept
    {
        return textures_[texture.index].slot;
    }
    [[nodiscard]] std::uint32_t physical_slot(RgBuffer buffer) const noexcept { return buffers_[buffer.index].slot; }
    [[nodiscard]] std::size_t physical_slot_count() const noexcept { return texture_slots_.size(); }
    [[nodiscard]] std::size_t physical_buffer_slot_count() const noexcept { return buffer_slots_.size(); }
    [[nodiscard]] const RgMemoryUsage& memory_usage() const noexcept { return memory_usage_; }
    [[nodiscard]] std::string to_dot() const;

private:
    friend class RgBuilder;
    friend class RgPassContext;

    using Invoke = Result<> (*)(const void* execute, RgPassContext& context);

    enum class BindingKind : std::uint8_t
    {
        TEXTURE,
        SAMPLER,
        BUFFER,
    };

    struct Binding
    {
        StringId id{};
        BindingKind kind = BindingKind::TEXTURE;
        std::uint32_t resource = RG_INVALID_INDEX;
        SamplerType sampler = SamplerType::LINEAR_CLAMP;
        std::uint32_t mip = RG_INVALID_INDEX;
    };

    struct Pass
    {
        const char* name = nullptr;
        const profiler::ZoneSite* zone = nullptr;
        const void* execute = nullptr;
        Invoke invoke = nullptr;
        std::uint32_t first_access = 0;
        std::uint32_t access_count = 0;
        std::uint32_t first_binding = 0;
        std::uint32_t binding_count = 0;
        std::array<RgColorTarget, RG_MAX_COLOR_TARGETS> color_targets{};
        std::uint32_t color_target_count = 0;
        RgDepthTarget depth_target;
        RgDrawGroup draw_group = RgDrawGroup::SCENE;
        bool side_effect = false;
        bool records_outside_graph = false;
        bool culled = false;
    };

    struct TextureNode
    {
        RgTextureDesc desc;
        RgTextureUsage usage;
        nvrhi::ITexture* imported = nullptr;
        RgLifetime lifetime;
        std::uint32_t slot = RG_INVALID_INDEX;
    };

    struct BufferNode
    {
        RgBufferDesc desc;
        nvrhi::IBuffer* imported = nullptr;
        RgLifetime lifetime;
        std::uint32_t slot = RG_INVALID_INDEX;
    };

    struct TextureSlot
    {
        RgTextureDesc desc;
        RgTextureUsage usage;
        std::uint32_t busy_until = 0;
    };

    struct BufferSlot
    {
        RgBufferDesc desc;
        std::uint32_t busy_until = 0;
    };

    std::uint32_t begin_pass(const char* name, std::source_location location);
    void add_access(std::uint32_t pass, const Access& access);
    void add_binding(std::uint32_t pass, const Binding& binding);
    [[nodiscard]] const char* store_name(std::string_view name);
    [[nodiscard]] bool declares(const Pass& pass, ResourceKind kind, std::uint32_t resource) const noexcept;
    [[nodiscard]] const char* resource_name(const Access& access) const noexcept;
    [[nodiscard]] std::span<const Access> accesses(const Pass& pass) const noexcept;
    [[nodiscard]] std::span<const Binding> bindings(const Pass& pass) const noexcept;
    [[nodiscard]] bool is_imported(const Access& access) const noexcept;
    [[nodiscard]] RgLifetime& lifetime(const Access& access) noexcept;
    void cull();
    [[nodiscard]] Result<> check_reads_have_writers();
    void compute_lifetimes();
    void assign_texture_slots();
    void assign_buffer_slots();
    void measure_memory();
    [[nodiscard]] Result<> acquire_physical(detail::RgResources& resources);
    [[nodiscard]] nvrhi::ITexture* physical_texture(std::uint32_t texture) const noexcept;
    [[nodiscard]] nvrhi::IBuffer* physical_buffer(std::uint32_t buffer) const noexcept;
    void transition_reads(const Pass& pass, nvrhi::ICommandList& commands) const;

    LinearArena arena_;
    std::vector<Pass> passes_;
    std::size_t pass_count_ = 0;
    std::vector<TextureNode> textures_;
    std::vector<BufferNode> buffers_;
    std::vector<Access> accesses_;
    std::vector<Binding> bindings_;
    std::vector<TextureSlot> texture_slots_;
    std::vector<BufferSlot> buffer_slots_;
    RgMemoryUsage memory_usage_;
    std::vector<std::uint8_t> live_textures_;
    std::vector<std::uint8_t> live_buffers_;
    std::vector<std::uint32_t> order_;
    std::vector<nvrhi::ITexture*> physical_textures_;
    std::vector<nvrhi::IBuffer*> physical_buffers_;
    std::unordered_map<const char*, const profiler::ZoneSite*> zones_;
};

template <class Setup, class Execute>
RgPassId RenderGraph::add_pass(const char* name, Setup&& setup, Execute&& execute, std::source_location location)
{
    using ExecuteFn = std::decay_t<Execute>;
    static_assert(std::is_trivially_destructible_v<ExecuteFn>, "Capture only references, pointers, and values");

    const auto index = begin_pass(name, location);
    RgBuilder builder(*this, index);
    setup(builder);

    auto& pass = passes_[index];
    pass.execute = arena_.create<ExecuteFn>(std::forward<Execute>(execute));
    pass.invoke = [](const void* fn, RgPassContext& context) -> Result<>
    { return (*static_cast<const ExecuteFn*>(fn))(context); };
    return {index};
}

}
