#ifndef AX25_MODULATOR_H
#define AX25_MODULATOR_H

#ifndef __cplusplus
#error This header is C++ only!
#endif

#include "core/audio_stream.h"
#include "core/audio_path.h"
#include "protocols/AX25/AX25Encoder.hpp"
#include "protocols/AX25/AX25Constants.hpp"

#include <cstdint>
#include <memory>
#include <array>

namespace AX25
{

class AX25Modulator {
public:
    AX25Modulator();

    ~AX25Modulator();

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
     * Sends chunk of a AX25 frame.
     * 
     * @param encoder The AX25 encoder for the frame to send.
     * @return true if the frame transmission has been completed.
     */
    bool sendFrameChunk(AX25Encoder &encoder);

    /**
     * Terminate baseband transmission.
     */
    void stop();

private:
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

    static constexpr size_t TX_SAMPLES_PER_SYMBOL =
        TX_SAMPLE_RATE / SYMBOL_RATE;
    static constexpr size_t TX_CHUNK_SAMPLES =
        TX_SAMPLES_PER_SYMBOL * TX_CHUNK_SYMBOLS;

    static constexpr float PI = 3.141592f;
    static constexpr float MARK_PHASE_INC =
        2.0f * PI * MARK_FREQ / TX_SAMPLE_RATE;
    static constexpr float SPACE_PHASE_INC =
        2.0f * PI * SPACE_FREQ / TX_SAMPLE_RATE;
};

} /* AX25 */

#endif /* AX25_MODULATOR_H */
