#include <cstddef>
#include <cstring>
#include <cmath>
#include "protocols/AX25/AX25Modulator.hpp"

#if defined(PLATFORM_LINUX)
#include <stdio.h>
#endif

using namespace AX25;

AX25Modulator::AX25Modulator()
{
}

AX25Modulator::~AX25Modulator()
{
    terminate();
}

void AX25Modulator::init()
{
    baseband_buffer = std::make_unique<stream_sample_t[]>(2 * TX_CHUNK_SAMPLES);
    idleBuffer = baseband_buffer.get();
    txRunning = false;
}

void AX25Modulator::terminate()
{
    // Terminate an ongoing stream, if present
    if (txRunning) {
        audioStream_terminate(outStream);
        txRunning = false;
    }

    // Always ensure that outgoing audio path is closed
    audioPath_release(outPath);

    // Deallocate memory.
    baseband_buffer.reset();
}

bool AX25Modulator::start()
{
    if (txRunning)
        return true;

#ifndef PLATFORM_LINUX
    outPath = audioPath_request(SOURCE_MCU, SINK_RTX, PRIO_TX);
    if (outPath < 0)
        return false;

    outStream = audioStream_start(outPath, baseband_buffer.get(),
                                  2 * TX_CHUNK_SAMPLES, TX_SAMPLE_RATE,
                                  STREAM_OUTPUT | BUF_CIRC_DOUBLE);

    if (outStream < 0)
        return false;

    idleBuffer = outputStream_getIdleBuffer(outStream);
#endif

    txRunning = true;
    phase = 0.0f;

    return true;
}

bool AX25Modulator::sendFrameChunk(AX25Encoder &encoder)
{
    for (size_t i = 0; i < TX_CHUNK_SYMBOLS; ++i)
        writeSymbolToBaseband(encoder.get_next_symbol(), i);

    sendBaseband();

    return encoder.is_done();
}

void AX25Modulator::writeSymbolToBaseband(bool symbol, size_t symbolIndex)
{
    for (size_t sample = 0; sample < TX_SAMPLES_PER_SYMBOL; ++sample) {
        idleBuffer[symbolIndex * TX_SAMPLES_PER_SYMBOL + sample] =
            sinf(phase) * INT16_MAX;

        phase += symbol ? MARK_PHASE_INC : SPACE_PHASE_INC;

        if (phase >= 2 * PI)
            phase -= 2 * PI;
    }
}

void AX25Modulator::stop()
{
    if (txRunning == false)
        return;

    audioStream_stop(outStream);
    txRunning = false;
    idleBuffer = baseband_buffer.get();
    audioPath_release(outPath);
}

#ifndef PLATFORM_LINUX
void AX25Modulator::sendBaseband()
{
    if (txRunning == false)
        return;
    if (audioPath_getStatus(outPath) != PATH_OPEN)
        return;

    // Transmission is ongoing, synchronize with stream end before proceeding
    outputStream_sync(outStream, true);
    idleBuffer = outputStream_getIdleBuffer(outStream);
}
#else
void AX25Modulator::sendBaseband()
{
    FILE *outfile = fopen("/tmp/AX25_output.raw", "ab");

    for (size_t i = 0; i < TX_CHUNK_SAMPLES; i++) {
        auto s = idleBuffer[i];
        fwrite(&s, sizeof(s), 1, outfile);
    }

    fclose(outfile);
}
#endif
