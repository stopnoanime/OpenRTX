#ifndef OPMODE_APRS_H
#define OPMODE_APRS_H

#include "protocols/APRS/APRSConstants.hpp"
#include "protocols/AX25/AX25Frame.hpp"
#include "protocols/AX25/AX25Encoder.hpp"
#include "protocols/AX25/AX25Modulator.hpp"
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
    std::unique_ptr<AX25::AX25Frame> frame;
    std::unique_ptr<AX25::AX25Encoder> encoder;
    AX25::AX25Modulator modulator;
    bool txRunning = false;
};

#endif /* OPMODE_APRS_H */
