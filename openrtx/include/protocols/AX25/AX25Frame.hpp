#ifndef AX25_FRAME_H
#define AX25_FRAME_H

#ifndef __cplusplus
#error This header is C++ only!
#endif

#include <cstdint>
#include <cstddef>
#include <vector>
#include "protocols/AX25/AX25Callsign.hpp"

namespace AX25
{

class AX25Frame {
public:
    AX25Frame(const callsign_t &destination, const callsign_t &source,
              const std::vector<callsign_t> &repeaters, uint8_t control,
              uint8_t pid, const uint8_t *payload, size_t payload_size);

    const uint8_t *get_data() const;
    size_t get_size() const;

private:
    uint16_t compute_crc() const;

    std::vector<uint8_t> data;
};

} /* AX25 */

#endif /* AX25_FRAME_H */
