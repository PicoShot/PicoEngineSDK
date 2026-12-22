#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/core/options.hpp>
namespace pico::gui
{
PICO_API bool drag_float(const char* label, float* value, float speed, float min = 0, float max = 0,
                         const char* format = "%.3f", Slider flags = {});
PICO_API bool drag_float2(const char* label, float* values, float speed);
PICO_API bool drag_float3(const char* label, float* values, float speed);
PICO_API bool drag_float4(const char* label, float* values, float speed);
PICO_API bool drag_int(const char* label, int* value, float speed, int min, int max, const char* format,
                       Slider flags = {});
PICO_API bool drag_scalar(const char* label, Scalar type, void* value, float speed, const void* min, const void* max,
                          const char* format, Slider flags = {});
PICO_API bool drag_scalar_n(const char* label, Scalar type, void* values, int count, float speed, const void* min,
                            const void* max, const char* format, Slider flags = {});
PICO_API bool slider_scalar(const char* label, Scalar type, void* value, const void* min, const void* max,
                            const char* format, Slider flags = {});
PICO_API bool slider_float(const char* label, float* value, float min, float max, const char* format = "%.3f",
                           Slider flags = {});
PICO_API bool slider_int(const char* label, int* value, int min, int max, const char* format = "%d", Slider flags = {});
PICO_API bool color_edit3(const char* label, float* value, ColorEdit flags = {});
PICO_API bool color_edit4(const char* label, float* value, ColorEdit flags = {});
PICO_API bool input_text(const char* label, char* buffer, std::size_t size);
PICO_API bool input_text_with_hint(const char* label, const char* hint, char* buffer, std::size_t size);
PICO_API bool combo(const char* label, int* index, const char* const* items, int count);
PICO_API bool radio_button(const char* label, bool selected);
PICO_API bool radio_button(const char* label, int* index, int choice);
PICO_API bool small_button(const char* label);
PICO_API bool invisible_button(const char* name, glm::vec2 extent, Button flags = {});
PICO_API void set_item_default_focus();
PICO_API void set_keyboard_focus_here();
PICO_API void set_next_item_width(float width);
}
