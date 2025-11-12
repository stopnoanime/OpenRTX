#include "interfaces/platform.h"
#include "interfaces/delays.h"
#include "rtx/OpMode_APRS.hpp"
#include "rtx/rtx.h"
#include "interfaces/platform.h"
#include "interfaces/delays.h"
#include "interfaces/audio.h"
#include "interfaces/radio.h"
#include "protocols/APRS/APRSPositionReport.hpp"
#include "core/state.h"

using namespace APRS;

OpMode_APRS::OpMode_APRS()
{
}

OpMode_APRS::~OpMode_APRS()
{
    disable();
}

void OpMode_APRS::enable()
{
    modulator.init();
    txRunning = false;
}

void OpMode_APRS::disable()
{
    modulator.terminate();
    frame.reset();
    encoder.reset();
    txRunning = false;
}

void OpMode_APRS::update(rtxStatus_t *const status, const bool /*newCfg*/)
{
    if (platform_getPttStatus() && (status->txDisable == 0)) {
        txRunning = true;
    }

    if (txRunning) {
        if (status->opStatus != TX) {
            radio_enableTx();

            if (modulator.start()) {
                auto source = AX25::create_callsign("SQ9B", 7);
                auto destination = AX25::create_callsign("APRS", 0);
                auto repeaters = std::vector<AX25::callsign_t>{
                    AX25::create_callsign("WIDE1", 1)
                };

                const char *message_data;
                size_t message_len;
                position_report_t pos_report;

                if (state.gps_data.fix_quality > FIX_QUALITY_NO_FIX) {
                    message_len = create_position_report(
                        pos_report, state.gps_data, '/', '>', "OpenRTX APRS");
                    message_data = pos_report.data();
                } else {
                    message_data = "Hello from OpenRTX! No GPS fix.";
                    message_len = strlen(message_data);
                }

                frame = std::make_unique<AX25::AX25Frame>(
                    destination, source, repeaters, CONTROL_FIELD, PID_FIELD,
                    message_data, message_len);

                encoder = std::make_unique<AX25::AX25Encoder>(
                    frame->get_data(), frame->get_size());

                status->opStatus = TX;
                platform_ledOn(RED);
            }
        }

        if (modulator.sendFrameChunk(*encoder)) {
            txRunning = false;
            modulator.stop();
            status->opStatus = OFF;
            platform_ledOff(RED);
            radio_disableRtx();
            sleepFor(0u, 500u);
        }
    } else {
        sleepFor(0u, 30u);
    }
}