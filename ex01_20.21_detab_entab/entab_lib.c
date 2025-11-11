#include "entab.h"

static void flush_spaces(int *col, int *pending, char *out, int *w, int tabw) {
    // Replace *pending spaces starting at *col with tabs + spaces
    while (*pending > 0) {
        int toStop = tabw - (*col % tabw);
        if (toStop == tabw) toStop = tabw; // when at a tab stop, distance is tabw
        if (*pending >= toStop) {
            out[(*w)++] = '\t';
            *col += toStop;
            *pending -= toStop;
        } else {
            for (int i = 0; i < *pending; ++i) {
                out[(*w)++] = ' ';
            }
            *col += *pending;
            *pending = 0;
        }
    }
}

int entab_line(const char *in, char *out, int tabw) {
    int col = 0;
    int w = 0;
    int pending = 0; // count of consecutive spaces

    for (int i = 0; in[i] != '\0'; ++i) {
        unsigned char c = (unsigned char)in[i];
        if (c == ' ') {
            // Accumulate spaces; decide later how to emit
            pending++;
        } else {
            if (pending) {
                flush_spaces(&col, &pending, out, &w, tabw);
            }
            if (c == '\n') {
                out[w++] = '\n';
                col = 0;
            } else if (c == '\r') {
                out[w++] = '\r';
                col = 0;
            } else if (c == '\t') {
                // A literal tab in input: move to next stop
                out[w++] = '\t';
                int toStop = tabw - (col % tabw);
                if (toStop == tabw) toStop = tabw;
                col += toStop;
            } else {
                out[w++] = (char)c;
                col += 1;
            }
        }
    }
    if (pending) {
        flush_spaces(&col, &pending, out, &w, tabw);
    }
    out[w] = '\0';
    return w;
}
