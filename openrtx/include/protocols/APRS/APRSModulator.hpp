#ifndef APRS_MODULATOR_H
#define APRS_MODULATOR_H

#ifndef __cplusplus
#error This header is C++ only!
#endif

#include "core/audio_stream.h"
#include "core/audio_path.h"
#include "protocols/APRS/APRSConstants.hpp"
#include "protocols/APRS/APRSDatatypes.hpp"

#include <cstdint>
#include <memory>
#include <array>

namespace APRS
{

/**
 * Modulator device for APRS protocol.
 */
class APRSModulator
{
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
     * Generate and transmit the baseband signal obtained by AFSK modulation of
     * a given block of data. Due to bit stuffing the chunk might not be byte-aligned.
     *
     * @param chunk: APRS chunk to be sent.
     * @param bitLength: Length of the chunk in bits. 
     */
    void sendFrame(const chunk_t& chunk, uint8_t bitLength);

    /**
     * Terminate baseband transmission.
     */
    void stop();

private:

    /**
     * Emit the baseband stream towards the output stage, platform dependent.
     */
    void sendBaseband();

    std::unique_ptr< stream_sample_t[] > baseband_buffer;   ///< Buffer for baseband audio handling.
    stream_sample_t              *idleBuffer;               ///< Half baseband buffer, free for processing.
    streamId                     outStream;                 ///< Baseband output stream ID.
    pathId                       outPath;                   ///< Baseband output path ID.
    bool                         txRunning;                 ///< Transmission running.
    float                        phase;                     ///< Current phase for modulation.
};

} /* APRS */

#endif /* APRS_MODULATOR_H */
