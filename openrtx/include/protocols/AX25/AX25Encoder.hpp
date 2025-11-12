#ifndef AX25_ENCODER_H
#define AX25_ENCODER_H

#ifndef __cplusplus
#error This header is C++ only!
#endif

#include <cstdint>
#include <cstddef>

namespace AX25
{

class AX25Encoder {
public:
    AX25Encoder(const uint8_t* data, size_t size);

    bool get_next_symbol();

    bool is_done() const;

private:
    bool get_next_bit();
    
    const uint8_t* data;
    size_t data_size;

    uint8_t start_flag_count;
    uint8_t end_flag_count;

    uint8_t byte_index;
    uint8_t bit_stuffing_counter;
    bool last_symbol;
};

} /* AX25 */

#endif /* AX25_ENCODER_H */
