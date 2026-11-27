#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <getopt.h>

#include <shared/config.h>
#include <utils/wave.h>

#include <commands.h>

enum OPTIONS {
    OPT_JSON = 1000
};

static const char* short_options = "h";
static const struct option long_options[] = {
    { "json", no_argument, NULL, OPT_JSON },
    { "help", no_argument, NULL, 'h'      },
    { NULL  , 0          , NULL, 0        }
};

static void help(void) {
    printf(
        "Inspect WAV metadata and signal levels.\n"
        "                                       \n"
        "execution :                            \n"
        "  ./main info <input.wav> [options]    \n"
        "                                       \n"
        "options :                              \n"
        "  -o, --output    <path>               \n"
        "  -b, --bits      <8|16>               \n"
        "  -n, --normalize [peak]               \n"
        "  -v, --verbose                        \n"
        "  -h, --help                           \n"
        "                                       \n"
        "      --json                           \n"
    );
}

typedef struct {
    bool  json;
    char* filename;
} info_config;

static const char *format_str(int format) {
    switch (format) {
        case 1:  return "PCM (1)";
        default: return "UNKNOWN";
    }
}

static const char *channels_str(int channels) {
    switch (channels) {
        case 1:  return "1 (mono)";
        case 2:  return "2 (stereo)";
        default: return "UNKNOWN";
    }
}

static const char *bit_depth_str(int bits) {
    switch (bits) {
        case 8:  return "8-bit (unsigned)";
        case 16: return "16-bit";
        default: return "UNKNOWN";
    }
}

int run_info(int argc, char** argv, const config* cfg) {
    if (cfg->want_help) { help(); return EXIT_SUCCESS; }

    info_config info_cfg = {
        .json = false
    };

    int opt;
    int option_index = 0;

    while ((opt = getopt_long(argc, argv, short_options, long_options, &option_index)) != -1) {
        switch (opt) {
            case OPT_JSON: info_cfg.json = true; break;
            case 'h':      help();               return EXIT_SUCCESS;
            case '?':                            // FALLTHROUGH;
            default :      help();               return EXIT_FAILURE;
        }
    }

    // no filename given
    if (optind >= argc || argv[optind] == NULL) { help(); return EXIT_FAILURE; }

    info_cfg.filename = argv[optind];

    wave wav;
    if ((wav = wave_create()) == NULL) { return EXIT_FAILURE; }

    if (wave_read(wav, info_cfg.filename) == -1) { wave_destroy(wav); return EXIT_FAILURE; }
    wave_info wav_info;
    if ((wav_info = wave_get_info(wav)) == NULL) { wave_destroy(wav); return EXIT_FAILURE; }

    const char* format = format_str(wav_info->format);
    const char* channels = channels_str(wav_info->channels);
    const char* bit_depth = bit_depth_str(wav_info->bit_depth);

    #define FMT(f, ...) f
    #define VAL(f, ...) __VA_OPT__(,) __VA_ARGS__

    #define WAV_INFO(X) \
        X("File        : %s         \n", info_cfg.filename)     \
        X("Format      : %s         \n", format)                \
        X("Channels    : %s         \n", channels)              \
        X("Sample Rate : %d Hz      \n", wav_info->sample_rate) \
        X("Bit Depth   : %s         \n", bit_depth)             \
        X("Byte Rate   : %d B/s     \n", wav_info->byte_rate)   \
        X("Block Align : %d B/frame \n", wav_info->block_align) \
        X("Frames      : %ld        \n", wav_info->frames_nb)   \
        X("Duration    : %f s       \n", wav_info->duration_s)  \
        X("                         \n")                        \
        X("Signal Stats (normalized [-1.0, 1.0]) : \n")         \
        X("  Peak      : \n") \
        X("  RMS       : \n") \
        X("  DC Offset : \n") \
        X("  Clipping  : \n")

    printf(WAV_INFO(FMT) WAV_INFO(VAL));

    // TODO : json version

    #undef WAV_INFO
    #undef VAL
    #undef FMT

    wave_destroy(wav_info);
    wave_destroy(wav);
    return EXIT_SUCCESS;
}
