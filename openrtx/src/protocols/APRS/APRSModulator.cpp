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
    baseband_buffer = std::make_unique< stream_sample_t[] >(2 * APRS_TX_CHUNK_SAMPLES);
    idleBuffer      = baseband_buffer.get();
    txRunning       = false;
}

void APRSModulator::terminate()
{
    // Terminate an ongoing stream, if present
    if(txRunning)
    {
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
    if(txRunning)
        return true;

    #ifndef PLATFORM_LINUX
    outPath = audioPath_request(SOURCE_MCU, SINK_RTX, PRIO_TX);
    if(outPath < 0)
        return false;

    outStream = audioStream_start(outPath, baseband_buffer.get(),
                                  2*APRS_TX_CHUNK_SAMPLES, APRS_TX_SAMPLE_RATE,
                                  STREAM_OUTPUT | BUF_CIRC_DOUBLE);

    if(outStream < 0)
        return false;

    idleBuffer = outputStream_getIdleBuffer(outStream);
    #endif

    txRunning = true;
    phase = 0.0f;

    return true;
}

void APRSModulator::sendFrame(const chunk_t& chunk, uint8_t bitLength)
{
    size_t sampleIndex = 0;

    for(uint32_t bit = 0; bit < bitLength; ++bit)
    {
        const uint8_t b = (chunk[bit / 8] >> (bit % 8)) & 0x1;
        const float phaseInc = b ? APRS_MARK_PHASE_INC : APRS_SPACE_PHASE_INC;

        for(size_t s = 0; s < APRS_TX_SAMPLES_PER_SYMBOL; ++s)
        {
            idleBuffer[sampleIndex++] = sinf(phase) * INT16_MAX;
            phase += phaseInc;

            if(phase >= 2 * PI) 
                phase -= 2 * PI;
        }
    }

    // If the chunk produced fewer samples than the buffer, zero the rest
    while(sampleIndex < APRS_TX_CHUNK_SAMPLES)
        idleBuffer[sampleIndex++] = 0;

    sendBaseband();
}

void APRSModulator::stop()
{
    if(txRunning == false)
        return;

    audioStream_stop(outStream);
    txRunning  = false;
    idleBuffer = baseband_buffer.get();
    audioPath_release(outPath);
}

#ifndef PLATFORM_LINUX
void APRSModulator::sendBaseband()
{
    if(txRunning == false) return;
    if(audioPath_getStatus(outPath) != PATH_OPEN) return;

    // Transmission is ongoing, syncronise with stream end before proceeding
    outputStream_sync(outStream, true);
    idleBuffer = outputStream_getIdleBuffer(outStream);
}
#else
void APRSModulator::sendBaseband()
{
    FILE *outfile = fopen("/tmp/APRS_output.raw", "ab");

    for(size_t i = 0; i < APRS_TX_CHUNK_SAMPLES; i++)
    {
        auto s = idleBuffer[i];
        fwrite(&s, sizeof(s), 1, outfile);
    }

    fclose(outfile);
}
#endif
