#ifndef AX25_CALLSIGN_H
#define AX25_CALLSIGN_H

#ifndef __cplusplus
#error This header is C++ only!
#endif

#include <cstdint>
#include <cstring>
#include <array>

namespace AX25
{

using callsign_t = std::array<uint8_t, 7>;

callsign_t create_callsign(const char* callsign, uint8_t ssid);

} /* AX25 */

#endif /* AX25_CALLSIGN_H */
