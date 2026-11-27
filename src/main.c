#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <getopt.h>
#include <string.h>

#include <shared/config.h>

#include <commands.h>

struct command {
    const char* name;
    int (*fn)(int, char**, const config*);
};

const struct command commands[] = {
    // --- inspection and analysis
    { "info"              , run_info               },
    { "analyze"           , run_analyze            },
    // --- filtering
    { "butterworth_filter", run_butterworth_filter },
    { "fft_filter"        , run_fft_filter         },
    { "fir_filter"        , run_fir_filter         },
    // --- synthesis & musical
    { "synth"             , run_synth              },
    { "accord"            , run_accord             },
    { "gamme"             , run_gamme              },
    // --- mixing, noise & effects
    { "mix"               , run_mix                },
    { "noise"             , run_noise              },
    { "delay"             , run_delay              },
    { NULL                , NULL     }
};

static const char* short_options = "+o:b:n:vh";
static const struct option long_options[] = {
    { "output"   , required_argument, NULL, 'o' },
    { "bits"     , required_argument, NULL, 'b' },
    { "normalize", required_argument, NULL, 'n' },
    { "verbose"  , no_argument      , NULL, 'v' },
    { "help"     , no_argument      , NULL, 'h' },
    { NULL       , 0                , NULL,  0  }
};

static void help(void) {
    printf(
        "./main <command> [positional_args] [options]\n"
        "\n"
        "commands : \n"
        "  todo\n"
        "options : \n"
        "  -o, --output    <path> \n"
        "  -b, --bits      <8|16> \n"
        "  -n, --normalize [peak] \n"
        "  -v, --verbose          \n"
        "  -h, --help             \n"
    );
}

int main(int argc, char** argv) {
    config cfg = {
        .output_dir = "out/out.wav",
        .bits = 16,
        .normalize = 0.95,
        .verbose = false,
        .want_help = false
    };

    int opt;
    int option_index = 0;

    while ((opt = getopt_long(argc, argv, short_options, long_options, &option_index)) != -1) {
        switch (opt) {
            case 'o': cfg.output_dir = optarg;      break;
            case 'b': cfg.bits = atoi(optarg);      break;
            case 'n': cfg.normalize = atof(optarg); break;
            case 'v': cfg.verbose = true;           break;
            case 'h': cfg.want_help = true;         break;
            case '?':                      // FALLTHROUGH;
            default : help();         return EXIT_FAILURE;
        }
    }

    // no command given or only --help
    if (optind >= argc || argv[optind] == NULL) {
        help();
        return cfg.want_help ? EXIT_SUCCESS : EXIT_FAILURE;
    }

    const char* command_name = argv[optind];
    size_t i = 0;
    while (commands[i].name != NULL && strcmp(commands[i].name, command_name) != 0) { i++; }
    if (commands[i].name != NULL && commands[i].fn != NULL) {
        int sub_argc = argc - optind;
        char** sub_argv = argv + optind;
        optind = 1;
        return commands[i].fn(sub_argc, sub_argv, &cfg);
    }

    fprintf(stderr, "Error : unknown command '%s'.\n", command_name);
    help();
    return EXIT_FAILURE;
}
