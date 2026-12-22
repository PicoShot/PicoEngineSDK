#pragma once

#if defined(_MSC_VER)
#define PICO_DEBUG_BREAK() __debugbreak()
#elif defined(__clang__)
#define PICO_DEBUG_BREAK() __builtin_debugtrap()
#else
#define PICO_DEBUG_BREAK() __builtin_trap()
#endif
