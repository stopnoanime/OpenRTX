#ifndef APRS_CONSTANTS_H
#define APRS_CONSTANTS_H

#ifndef __cplusplus
#error This header is C++ only!
#endif

#include <cstddef>
#include "protocols/AX25/AX25Callsign.hpp"

namespace APRS
{

static constexpr size_t CONTROL_FIELD = 0x03;
static constexpr size_t PID_FIELD = 0xF0;

} // namespace APRS

#endif // APRS_CONSTANTS_H
