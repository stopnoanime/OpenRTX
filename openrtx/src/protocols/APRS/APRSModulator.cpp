#include <new>
#include <cstddef>
#include <cstring>
#include <cmath>
#include "protocols/APRS/APRSModulator.hpp"

#if defined(PLATFORM_LINUX)
#include <stdio.h>
#endif

using namespace APRS;

APRSModulator::APRSModulator()
{
}

APRSModulator::~APRSModulator()
{
    terminate();
}

void APRSModulator::init()
{
    baseband_buffer =
        std::make_unique<stream_sample_t[]>(2 * APRS_TX_CHUNK_SAMPLES);
    idleBuffer = baseband_buffer.get();
    txRunning = false;
}

void APRSModulator::terminate()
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

bool APRSModulator::start()
{
    if (txRunning)
        return true;

#ifndef PLATFORM_LINUX
    outPath = audioPath_request(SOURCE_MCU, SINK_RTX, PRIO_TX);
    if (outPath < 0)
        return false;

    outStream = audioStream_start(outPath, baseband_buffer.get(),
                                  2 * APRS_TX_CHUNK_SAMPLES,
                                  APRS_TX_SAMPLE_RATE,
                                  STREAM_OUTPUT | BUF_CIRC_DOUBLE);

    if (outStream < 0)
        return false;

    idleBuffer = outputStream_getIdleBuffer(outStream);
#endif

    txRunning = true;
    phase = 0.0f;

    return true;
}

bool APRSModulator::sendFrame(frame_state_t &state)
{
    bool wasFinal = false;

    for (size_t i = 0; i < APRS_TX_CHUNK_SYMBOLS; ++i) {
        bool bit = getNextBit(state, wasFinal);

        // NRZI encoding
        if (!bit)
            state.symbol = !state.symbol;

        writeSymbolToBaseband(state.symbol, i);
    }

    sendBaseband();

    return wasFinal;
}

void APRSModulator::writeSymbolToBaseband(bool symbol, size_t symbolIndex)
{
    for (size_t sample = 0; sample < APRS_TX_SAMPLES_PER_SYMBOL; ++sample) {
        idleBuffer[symbolIndex * APRS_TX_SAMPLES_PER_SYMBOL + sample] =
            sinf(phase) * 10000;
        phase += symbol ? APRS_MARK_PHASE_INC : APRS_SPACE_PHASE_INC;
        ;

        if (phase >= 2 * PI)
            phase -= 2 * PI;
    }
}

bool APRSModulator::getNextBit(frame_state_t &state, bool &wasFinal)
{
    if (state.bit_stuffing_counter == 5) {
        state.bit_stuffing_counter = 0;
        return false;
    }

    uint8_t byte = (state.start_flags > 0) ? 0x7E :
                   (state.frame_size > 0)  ? *state.frame :
                                             0x7E;

    bool bit = (byte >> state.byte_index) & 0x1;

    // Only do bit stuffing for actual frame data
    if (state.start_flags == 0 && state.frame_size > 0) {
        state.bit_stuffing_counter = bit ? state.bit_stuffing_counter + 1 : 0;
    }

    state.byte_index++;

    if (state.byte_index == 8) {
        state.byte_index = 0;

        if (state.start_flags > 0) {
            state.start_flags--;
        } else if (state.frame_size > 0) {
            state.frame_size--;
            state.frame++;
        } else {
            state.end_flags--;
        }
    }

    if (state.end_flags == 0)
        wasFinal = true;

    return bit;
}

void APRSModulator::stop()
{
    if (txRunning == false)
        return;

    audioStream_stop(outStream);
    txRunning = false;
    idleBuffer = baseband_buffer.get();
    audioPath_release(outPath);
}

#ifndef PLATFORM_LINUX
void APRSModulator::sendBaseband()
{
    if (txRunning == false)
        return;
    if (audioPath_getStatus(outPath) != PATH_OPEN)
        return;

    // Transmission is ongoing, syncronise with stream end before proceeding
    outputStream_sync(outStream, true);
    idleBuffer = outputStream_getIdleBuffer(outStream);
}
#else
void APRSModulator::sendBaseband()
{
    FILE *outfile = fopen("/tmp/APRS_output.raw", "ab");

    for (size_t i = 0; i < APRS_TX_CHUNK_SAMPLES; i++) {
        auto s = idleBuffer[i];
        fwrite(&s, sizeof(s), 1, outfile);
    }

    fclose(outfile);
}
#endif
