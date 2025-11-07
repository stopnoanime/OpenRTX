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
    platform_ledOn(GREEN);
}

void OpMode_APRS::disable()
{
    modulator.terminate();
    platform_ledOff(GREEN);
}

void OpMode_APRS::update(rtxStatus_t *const status, const bool /*newCfg*/)
{
    if (platform_getPttStatus() && (status->txDisable == 0)) {
        if (status->opStatus != TX) {
            radio_enableTx();

            if (modulator.start()) {
                status->opStatus = TX;
                platform_ledOn(RED);
            }
        }

        APRS::chunk_t chunk{ 0x01, 0x12, 0x34, 0x55, 0xEE, 0xFF, 0x00, 0xAB,
                             0xCD, 0xEF, 0x99, 0x88, 0x77, 0x66, 0x55, 0x44,
                             0x33, 0x22, 0x11, 0x00, 0xAA, 0xBB, 0xCC, 0xDD };
        modulator.sendFrame(chunk, APRS_CHUNK_SYMBOLS);
    } else {
        if (status->opStatus == TX) {
            modulator.stop();
            status->opStatus = OFF;
            platform_ledOff(RED);
            radio_disableRtx();
        }
    }

    sleepFor(0u, 30u);
}
