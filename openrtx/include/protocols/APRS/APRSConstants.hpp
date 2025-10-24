#ifndef APRS_CONSTANTS_H
#define APRS_CONSTANTS_H

#include <cstdint>
#include <cstddef>
#include <array>

#ifndef __cplusplus
#error This header is C++ only!
#endif

namespace APRS
{

static constexpr size_t APRS_SYMBOL_RATE = 1200;
static constexpr size_t APRS_MAX_FRAME_BYTES = 256;

static constexpr size_t APRS_CHUNK_BYTES = 24;
static constexpr size_t APRS_CHUNK_SYMBOLS = APRS_CHUNK_BYTES * 8;

static constexpr size_t APRS_TX_SAMPLE_RATE = 12000;
static constexpr size_t APRS_TX_SAMPLES_PER_SYMBOL = APRS_TX_SAMPLE_RATE / APRS_SYMBOL_RATE;
static constexpr size_t APRS_TX_CHUNK_SAMPLES = APRS_TX_SAMPLES_PER_SYMBOL * APRS_CHUNK_SYMBOLS;
    
static constexpr float APRS_MARK_FREQ = 1200.0f;
static constexpr float APRS_SPACE_FREQ = 2200.0f;

static constexpr float PI = 3.141592f;
static constexpr float APRS_MARK_PHASE_INC = 2.0f * PI * APRS_MARK_FREQ / APRS_TX_SAMPLE_RATE;
static constexpr float APRS_SPACE_PHASE_INC = 2.0f * PI * APRS_SPACE_FREQ / APRS_TX_SAMPLE_RATE;

}      // namespace APRS

#endif // APRS_CONSTANTS_H
