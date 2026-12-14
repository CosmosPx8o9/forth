#ifndef OPTN_H
#define OPTN_H

#include <stdbool.h>

#define DEFAULT_OPTION { .fname = NULL, .load_dict = NULL, .no_repl = false }

typedef struct {
    const char *fname;
    const char *load_dict;
    bool no_repl;
} options;

int parse_cli(int argc, char *argv[], options *opt);

#endif
