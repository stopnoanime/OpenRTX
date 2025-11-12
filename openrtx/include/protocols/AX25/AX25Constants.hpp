#ifndef AX25_CONSTANTS_H
#define AX25_CONSTANTS_H

#include <cstdint>
#include <cstddef>
#include <array>

#ifndef __cplusplus
#error This header is C++ only!
#endif

namespace AX25
{

static constexpr size_t SYMBOL_RATE = 1200;
static constexpr size_t MARK_FREQ = 1200;
static constexpr size_t SPACE_FREQ = 2200;

static constexpr size_t TX_CHUNK_SYMBOLS = 64;
static constexpr size_t TX_SAMPLE_RATE = 12000;

} /* AX25 */

#endif // AX25_CONSTANTS_H
