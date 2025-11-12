#ifndef APRS_POSITION_REPORT_H
#define APRS_POSITION_REPORT_H

#ifndef __cplusplus
#error This header is C++ only!
#endif

#include "protocols/AX25/AX25Frame.hpp"
#include "protocols/AX25/AX25Callsign.hpp"
#include "protocols/APRS/APRSConstants.hpp"
#include "core/gps.h"
#include <vector>
#include <cstdint>
#include <memory>

namespace APRS
{

static constexpr size_t POSITION_REPORT_DATA_LENGTH = 21;
static constexpr size_t POSITION_REPORT_COMMENT_LENGTH = 40;
static constexpr size_t POSITION_REPORT_MAX_LENGTH =
    POSITION_REPORT_DATA_LENGTH + POSITION_REPORT_COMMENT_LENGTH;

using position_report_t = std::array<char, POSITION_REPORT_MAX_LENGTH>;

uint8_t create_position_report(position_report_t &report, const gps_t &gps,
                               char symbol_table = '/', char symbol_code = '>',
                               const char *comment = "");

} /* APRS */

#endif /* APRS_POSITION_REPORT_H */
