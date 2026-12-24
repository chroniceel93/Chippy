#include "tehAUDIO.h"

#include <cstdint>
#include <cstdlib>

using namespace chippy;

tehAUDIO::tehAUDIO(tehBEEP& in) {
    this->speaker = &in;

    this->toneHz = 200;
    this->toneVolume = 0xFFF;

    // Get the current sample-rate and sample size from the audio interface, and
    // configure buffer parameters accordingly
    this->samplesPerSecond = this->speaker->get_sample_rate();
    this->bytesPerSample = this->speaker->get_bytes_per_sample();
    this->squareWavePeriod = this->samplesPerSecond / this->toneHz;
    this->halfWavePeriod = this->squareWavePeriod / 2;
    this->sampleCount = this->samplesPerSecond / 60;
    this->bufferSize = (this->sampleCount * 4) * this->bytesPerSample;
    // this->runningSampleIndex = 0;
    // Initialize, and allocate the RingBuffer.
    // this->buffer.Size = this->bufferSize;
    // this->buffer.writeCursor = 0;
    // this->buffer.playCursor = 0;
    this->audio_buffer = malloc(this->bufferSize);
    // this->buffer.data = malloc(this->buffer.Size);

    // Zero out buffer
    for (int i = 0; i < this->bufferSize ; i++) {
        // Cast the pointer to Uint8, offset by i, and dereference
        *((uint8_t*)this->audio_buffer + i) = 0;
    }

    this->soundNeeded = true;
}

tehAUDIO::~tehAUDIO() {
    free(this->audio_buffer);
}

void tehAUDIO::sendDataToBuffer() {
    this->speaker->copy_audio((uint8_t*)(this->audio_buffer), this->bufferSize);
    return;
}

/**
 * NOTICE:
 * 
 * Either the output of this function is incorrect, audio playback is too in 
 *   Windows, or WINE is exhibiting an unknown issue. The tone sounds higher 
 *   pitched than it should.
*/

void tehAUDIO::GenerateSamples(bool mute) {
    int16_t sampleValue = 0; // Holds the evaluated sample value in our loops.

    // Set the pointer to our destination buffer.
    int16_t* dest = (int16_t*) ((uint8_t*)(this->audio_buffer));
    // If muted, set volume to 0. This generates a flat waveform.
    int tone = (mute) ? 0 : this->toneVolume;
    // Stores the calculation of how many samples to generated.
    int samples = this->bufferSize / this->bytesPerSample;

    // Generating samples is dead simple, here - Since we're just making a
    //  square wave. For each loop, we determine if the waveform is high or low,
    //  and then generate the sample twice - Necessary for stereo audio.
    for (int i = 0; i < samples; i++) {
        sampleValue = 
            ((this->runningSampleIndex++ / this->halfWavePeriod) %2) 
                ? tone : -tone;
        *dest++ = sampleValue;
        *dest++ = sampleValue;
    }

    // Our buffer should now be filled!
    return;
}

void tehAUDIO::SoundTick(bool mute) {
    if (this->speaker->get_buffer_size() < this->bufferSize) {
        this->GenerateSamples(mute);
        this->sendDataToBuffer();
    }
    return;
}