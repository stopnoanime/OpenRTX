#ifndef APRS_DATATYPES_H
#define APRS_DATATYPES_H

#include <cstdint>
#include <array>

#ifndef __cplusplus
#error This header is C++ only!
#endif

namespace APRS
{

using chunk_t = std::array< uint8_t, APRS_CHUNK_BYTES >;

}  // namespace APRS

#endif  // APRS_DATATYPES_H
