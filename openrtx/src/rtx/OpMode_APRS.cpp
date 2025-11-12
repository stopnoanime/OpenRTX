#include "interfaces/platform.h"
#include "interfaces/delays.h"
#include "rtx/OpMode_APRS.hpp"
#include "rtx/rtx.h"
#include "interfaces/platform.h"
#include "interfaces/delays.h"
#include "interfaces/audio.h"
#include "interfaces/radio.h"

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
                auto source = AX25::create_callsign("SQ9B", 0);
                auto destination = AX25::create_callsign("APRS", 0);
                auto repeaters = std::vector<AX25::callsign_t>{
                    AX25::create_callsign("WIDE1", 1)
                };

                const char *message = "Hello from OpenRTX APRS!";

                frame = std::make_unique<AX25::AX25Frame>(
                    destination, source, repeaters, CONTROL_FIELD, PID_FIELD,
                    reinterpret_cast<const uint8_t *>(message),
                    strlen(message));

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