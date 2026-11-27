#pragma once

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    bool want_help;
    bool verbose;
    uint8_t bits;
    double normalize;
    char* output_dir;
} config;
