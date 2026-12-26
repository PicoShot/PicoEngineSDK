#pragma once

#include <pico/debug_ui/detail/debug_ui_fonts.hpp>

#include <memory>

struct ImGuiContext;

namespace pico
{
class FileSystem;
}

namespace pico::detail
{

class GuiContext
{
public:
    explicit GuiContext(const FileSystem& files);
    ~GuiContext();

    GuiContext(const GuiContext&) = delete;
    GuiContext& operator=(const GuiContext&) = delete;

    void set_display_scale(float scale);

    class Scope
    {
    public:
        explicit Scope(const GuiContext& gui);
        ~Scope();

        Scope(const Scope&) = delete;
        Scope& operator=(const Scope&) = delete;

    private:
        ImGuiContext* previous_;
    };

private:
    ImGuiContext* context_;
    DebugUiFonts fonts_;
    float display_scale_ = 0.0f;
};

}
