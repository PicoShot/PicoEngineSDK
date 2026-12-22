#pragma once

#define PICO_DETAIL_CONCAT_INNER(a, b) a##b
#define PICO_CONCAT(a, b) PICO_DETAIL_CONCAT_INNER(a, b)
