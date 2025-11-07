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
        uint8_t frame[] = { 0xa6, 0xa2, 0x72, 0x84, 0x40, 0x40, 0xe0, 0xa6,
                            0xa2, 0x72, 0x84, 0x40, 0x40, 0x61, 0x03, 0xf0,
                            0x68, 0x65, 0x6c, 0x6c, 0x6f, 0xd1, 0xd0 };
        frame_state_t state;

        if (status->opStatus != TX) {
            radio_enableTx();

            if (modulator.start()) {
                status->opStatus = TX;
                platform_ledOn(RED);
            }

            state.frame = frame;
            state.frame_size = sizeof(frame);
            state.start_flags = 4;
            state.end_flags = 4;
            state.byte_index = 0;
            state.bit_stuffing_counter = 0;
        }

        if (modulator.sendFrame(state)) {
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