#pragma once

#include <shared/config.h>

// --- inspection and analysis
extern int run_info(int argc, char** argv, const config* cfg);
extern int run_analyze(int argc, char** argv, const config* cfg);
// --- filtering
extern int run_butterworth_filter(int argc, char** argv, const config* cfg);
extern int run_fft_filter(int argc, char** argv, const config* cfg);
extern int run_fir_filter(int argc, char** argv, const config* cfg);
// --- synthesis & musical
extern int run_synth(int argc, char** argv, const config* cfg);
extern int run_accord(int argc, char** argv, const config* cfg);
extern int run_gamme(int argc, char** argv, const config* cfg);
// --- mixing, noise & effects
extern int run_mix(int argc, char** argv, const config* cfg);
extern int run_noise(int argc, char** argv, const config* cfg);
extern int run_delay(int argc, char** argv, const config* cfg);
