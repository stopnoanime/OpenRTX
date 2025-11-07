#ifndef OPMODE_APRS_H
#define OPMODE_APRS_H

#include "protocols/APRS/APRSModulator.hpp"
#include "OpMode.hpp"
#include "rtx/rtx.h"

class OpMode_APRS : public OpMode {
public:
    OpMode_APRS();
    ~OpMode_APRS();

    virtual void enable() override;
    virtual void disable() override;
    virtual void update(rtxStatus_t *const status, const bool newCfg) override;
    virtual opmode getID() override
    {
        return OPMODE_APRS;
    }

private:
    APRS::APRSModulator modulator;
    bool txRunning = false;
};

#endif /* OPMODE_APRS_H */
