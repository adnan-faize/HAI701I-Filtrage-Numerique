#pragma once

#include <stdlib.h>
#include <stdint.h>

typedef struct wave* wave;

typedef struct {
    uint16_t format;
    uint16_t channels;
    uint32_t sample_rate;
    uint16_t bit_depth;
    uint32_t byte_rate;
    uint16_t block_align;
    size_t frames_nb;
    double duration_s;
}* wave_info;

extern wave wave_create();

extern void wave_destroy(void* wav);

extern wave_info wave_get_info(const wave wav);

extern int wave_write(const wave wav, const char* filename);
extern int wave_read(wave wav, const char* filename);
