#include <stdlib.h>
#include <stdint.h>

#include <utils/wave.h>

struct wave {
    uint16_t format;      // 1 = PCM
    uint16_t channels;    // 1 (mono), 2 (stereo), ...
    uint32_t sample_rate; // Hz
    uint16_t bit_depth;   // 8 or 16
    size_t frames_nb;     // number of time frames (total_samples = frames_nb * channels)
    double* samples;      // normalized [-1.0, 1.0], interleaved if channels > 1
};
