#include "protocols/AX25/AX25Callsign.hpp"

namespace AX25
{
callsign_t create_callsign(const char *callsign, uint8_t ssid)
{
    callsign_t result = {};

    size_t callsign_len = strlen(callsign);
    for (size_t i = 0; i < 6; ++i) {
        char c = (i < callsign_len) ? callsign[i] : ' ';
        result[i] = static_cast<uint8_t>(c << 1);
    }

    result[6] = (ssid << 1) | 0xE0;
    return result;
}
} /* AX25 */