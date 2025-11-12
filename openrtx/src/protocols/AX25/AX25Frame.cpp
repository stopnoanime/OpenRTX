#include "protocols/AX25/AX25Frame.hpp"

using namespace AX25;

AX25Frame::AX25Frame(const callsign_t &destination, const callsign_t &source,
                     const std::vector<callsign_t> &repeaters, uint8_t control,
                     uint8_t pid, const uint8_t *payload, size_t payload_size)
{
    data.insert(data.end(), destination.begin(), destination.end());
    data.insert(data.end(), source.begin(), source.end());

    for (const auto &repeater : repeaters)
        data.insert(data.end(), repeater.begin(), repeater.end());

    // Last address byte has the LSB set to indicate end of address field
    data[data.size() - 1] |= 0x01;

    data.push_back(control);
    data.push_back(pid);

    data.insert(data.end(), payload, payload + payload_size);

    uint16_t crc = compute_crc();
    data.push_back(crc & 0xFF);
    data.push_back((crc >> 8) & 0xFF);
}

const uint8_t *AX25Frame::get_data() const
{
    return data.data();
}

size_t AX25Frame::get_size() const
{
    return data.size();
}

// Implementation taken from https://gist.github.com/andresv/4611897
uint16_t AX25Frame::compute_crc() const
{
    uint16_t crc = 0xFFFF;
    uint16_t crc16_table[] = { 0x0000, 0x1081, 0x2102, 0x3183, 0x4204, 0x5285,
                               0x6306, 0x7387, 0x8408, 0x9489, 0xa50a, 0xb58b,
                               0xc60c, 0xd68d, 0xe70e, 0xf78f };

    for (uint8_t x : data) {
        crc = (crc >> 4) ^ crc16_table[(crc & 0xf) ^ (x & 0xf)];
        crc = (crc >> 4) ^ crc16_table[(crc & 0xf) ^ (x >> 4)];
    }

    return ~crc;
}