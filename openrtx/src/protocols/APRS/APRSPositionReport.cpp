#include "protocols/APRS/APRSPositionReport.hpp"
#include <cstdio>
#include <cstring>
#include <cmath>

namespace
{

void base91_encode(char *buff, uint32_t value, int length)
{
    for (int i = length - 1; i >= 0; i--) {
        buff[i] = (value % 91) + 33;
        value /= 91;
    }
}

void base10_encode(char *buff, uint32_t value, int length)
{
    for (int i = length - 1; i >= 0; i--) {
        buff[i] = (value % 10) + '0';
        value /= 10;
    }
}

}

namespace APRS
{

uint8_t create_position_report(position_report_t &report, const gps_t &gps,
                               char symbol_table, char symbol_code,
                               const char *comment)
{
    // Data type
    report[0] = '@';

    // Timestamp
    base10_encode(&report[1], gps.timestamp.hour, 2);
    base10_encode(&report[3], gps.timestamp.minute, 2);
    base10_encode(&report[5], gps.timestamp.second, 2);
    report[7] = 'z';

    // Symbol table
    report[8] = symbol_table;

    // Latitude
    base91_encode(&report[9],
                  (90.0 - (float)gps.latitude / 1000000.0) * 380926.0, 4);

    // Longitude
    base91_encode(&report[13],
                  (180.0 + (float)gps.longitude / 1000000.0) * 190463.0, 4);

    // Symbol code
    report[17] = symbol_code;

    // For now no course/speed
    report[18] = report[19] = report[20] = ' ';

    // Comment
    if (comment == nullptr)
        return POSITION_REPORT_DATA_LENGTH;

    uint8_t comment_len =
        std::min(POSITION_REPORT_COMMENT_LENGTH, strlen(comment));

    std::copy(comment, comment + comment_len,
              &report[POSITION_REPORT_DATA_LENGTH]);

    return POSITION_REPORT_DATA_LENGTH + comment_len;
}

} /* APRS */