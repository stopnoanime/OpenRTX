#include "core/audio_path.h"
#include "core/audio_stream.h"
#include <cstdint>
#include <memory>
#include <array>

class APRSModulator {
private:
    static constexpr size_t APRS_SYMBOL_RATE = 1200;
    static constexpr size_t APRS_MAX_FRAME_SIZE = 256 * 8; // in bits

    static constexpr size_t APRS_TX_SAMPLE_RATE = 16000;
    static constexpr size_t APRS_FRAME_SAMPLES = (APRS_MAX_FRAME_SIZE * APRS_TX_SAMPLE_RATE) / APRS_SYMBOL_RATE;

    std::unique_ptr<stream_sample_t[]> baseband_buffer;
    streamId outStream;
    pathId outPath;
    bool txRunning;
public:
    APRSModulator();
    ~APRSModulator();

    void init();
    void terminate();

    bool start();
    void stop();

    void sendFrame(const std::array<uint8_t, 256>& frame);
};

APRSModulator::APRSModulator()
{
}

APRSModulator::~APRSModulator()
{
    terminate();
}

void APRSModulator::init()
{
    baseband_buffer = std::make_unique< stream_sample_t[] >(APRS_FRAME_SAMPLES);
    txRunning       = false;
}

void APRSModulator::terminate()
{
    if(txRunning)
    {
        audioStream_terminate(outStream);
        txRunning = false;
    }

    audioPath_release(outPath);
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
                                  APRS_FRAME_SAMPLES, APRS_TX_SAMPLE_RATE,
                                  STREAM_OUTPUT | BUF_LINEAR);
    if(outStream < 0)
        return false;

    #endif

    txRunning = true;

    return true;
}

void APRSModulator::stop()
{
    if(txRunning == false)
        return;

    audioStream_stop(outStream);
    txRunning  = false;
    audioPath_release(outPath);
}

void APRSModulator::sendFrame(const std::array<uint8_t, 256>& frame)
{
    // Fill baseband buffer with increasing sample values for testing
    for(size_t i = 0; i < APRS_FRAME_SAMPLES; i++)
        baseband_buffer[i] = i;

    outputStream_sync(outStream, false);
}