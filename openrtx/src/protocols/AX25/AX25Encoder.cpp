#include "protocols/AX25/AX25Encoder.hpp"

using namespace AX25;

AX25Encoder::AX25Encoder(const uint8_t *data, size_t size)
    : data(data)
    , data_size(size)
    , start_flag_count(4)
    , end_flag_count(4)
    , byte_index(0)
    , bit_stuffing_counter(0)
    , last_symbol(false)
{
}

bool AX25Encoder::get_next_symbol()
{
    if (is_done())
        return false;

    if (!get_next_bit())
        last_symbol = !last_symbol;

    return last_symbol;
}

bool AX25Encoder::is_done() const
{
    return end_flag_count == 0;
}

bool AX25Encoder::get_next_bit()
{
    if (bit_stuffing_counter == 5) {
        bit_stuffing_counter = 0;
        return false;
    }

    bool is_start_flag = (start_flag_count > 0);
    bool is_data_byte = (!is_start_flag && data_size > 0);

    uint8_t byte = is_data_byte ? data[0] : 0x7E;
    bool bit = (byte >> byte_index) & 0x1;

    // Only do bit stuffing for actual frame data
    if (is_data_byte)
        bit_stuffing_counter = bit ? bit_stuffing_counter + 1 : 0;

    byte_index++;
    if (byte_index == 8) {
        byte_index = 0;

        if (is_start_flag)
            start_flag_count--;
        else if (is_data_byte) {
            data++;
            data_size--;
        } else
            end_flag_count--;
    }

    return bit;
}