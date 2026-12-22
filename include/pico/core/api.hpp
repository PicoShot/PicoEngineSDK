#pragma once

#if defined(_WIN32)
#if defined(PICO_ENGINE_EXPORTS)
#define PICO_API __declspec(dllexport)
#else
#define PICO_API __declspec(dllimport)
#endif
#else
#define PICO_API __attribute__((visibility("default")))
#endif
