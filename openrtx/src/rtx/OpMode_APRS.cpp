#include "interfaces/platform.h"
#include "interfaces/delays.h"
#include "rtx/OpMode_APRS.hpp"

using namespace APRS;

OpMode_APRS::OpMode_APRS() : startTx(false)
{
}

OpMode_APRS::~OpMode_APRS()
{
    disable();
}

void OpMode_APRS::enable()
{
    modulator.init();
    startTx = false;
}

void OpMode_APRS::disable()
{
    startTx = false;
    modulator.terminate();
}

void OpMode_APRS::update(rtxStatus_t *const status, const bool /*newCfg*/)
{
    if(platform_getPttStatus() && (status->opStatus != TX) && (status->txDisable == 0))
    {
        if(modulator.start())
        {
            status->opStatus = TX;

            // For now we just send a single hardcoded chunk
            APRS::chunk_t chunk { 0x01, 0x12, 0x34, 0x55, 0xEE, 0xFF, 0x00 };
            modulator.sendFrame(chunk, 7 * 8);

            modulator.stop();
            status->opStatus = OFF;
        }
    }

    sleepFor(0u, 30u);
}
