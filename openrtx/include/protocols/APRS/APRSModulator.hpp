#ifndef APRS_MODULATOR_H
#define APRS_MODULATOR_H

#ifndef __cplusplus
#error This header is C++ only!
#endif

#include "core/audio_stream.h"
#include "core/audio_path.h"
#include "protocols/APRS/APRSConstants.hpp"

#include <cstdint>
#include <memory>
#include <array>

namespace APRS
{

struct frame_state_t {
    uint8_t *frame;
    uint16_t frame_size;
    uint8_t start_flags;
    uint8_t end_flags;

    uint8_t byte_index;
    uint8_t bit_stuffing_counter;
    bool symbol;
};

/**
 * Modulator device for APRS protocol.
 */
class APRSModulator {
public:
    /**
     * Constructor.
     */
    APRSModulator();

    /**
     * Destructor.
     */
    ~APRSModulator();

    /**
     * Allocate buffers for baseband audio generation and initialise modulator.
     */
    void init();

    /**
     * Forcefully shutdown modulator and deallocate data buffers.
     */
    void terminate();

    /**
     * Start the modulator.
     *
     * @return true if the modulator has been successfully started.
     */
    bool start();

    /**
     * Sends chunk of a APRS frame.
     * 
     * @param state Frame state that is maintained between calls.
     * @return true if the frame transmission has been completed.
     */
    bool sendFrame(frame_state_t &state);

    /**
     * Terminate baseband transmission.
     */
    void stop();

private:
    /**
     * Get next bit for the frame, handling bit stuffing and flags.
     */
    bool getNextBit(frame_state_t &state, bool &wasFinal);

    /**
     * Write a symbol to the baseband buffer.
     */
    void writeSymbolToBaseband(bool symbol, size_t symbolIndex);

    /**
     * Emit the baseband stream towards the output stage, platform dependent.
     */
    void sendBaseband();

    std::unique_ptr<stream_sample_t[]>
        baseband_buffer;         ///< Buffer for baseband audio handling.
    stream_sample_t *idleBuffer; ///< Half baseband buffer, free for processing.
    streamId outStream;          ///< Baseband output stream ID.
    pathId outPath;              ///< Baseband output path ID.
    bool txRunning;              ///< Transmission running.
    float phase;                 ///< Current phase for modulation.
};

} /* APRS */

#endif /* APRS_MODULATOR_H */
