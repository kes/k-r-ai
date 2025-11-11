// detab_main.c — CLI wrapper for detab_line (default width 8)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "detab.h"

static int parse_tabwidth(int argc, char **argv) {
    int tabw = 8;
    if (argc == 3 && strcmp(argv[1], "-t") == 0) {
        char *end = NULL;
        long v = strtol(argv[2], &end, 10);
        if (!end || *end != '\0' || v <= 0 || v > 256) {
            fprintf(stderr, "Invalid tab width: %s\n", argv[2]);
            exit(EXIT_FAILURE);
        }
        tabw = (int)v;
    } else if (argc != 1) {
        fprintf(stderr, "Usage: %s [-t width]\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    return tabw;
}

int main(int argc, char **argv) {
    int tabw = parse_tabwidth(argc, argv);

    char inbuf[4096];
    char outbuf[16384];

    while (fgets(inbuf, sizeof inbuf, stdin) != NULL) {
        detab_line(inbuf, outbuf, tabw);
        fputs(outbuf, stdout);
    }
    if (ferror(stdin)) {
        perror("fgets");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
