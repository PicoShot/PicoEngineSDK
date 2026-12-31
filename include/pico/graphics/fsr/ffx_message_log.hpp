#pragma once

#if defined(_WIN32) && defined(PICO_HAS_FSR)

#include <cstdint>

namespace pico::detail
{

void log_ffx_message(std::uint32_t type, const wchar_t* message);

}

#endif
