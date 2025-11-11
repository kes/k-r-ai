#include "detab.h"

int detab_line(const char *in, char *out, int tabw) {
    int col = 0;
    int w = 0; // bytes written to out
    for (int i = 0; in[i] != '\0'; ++i) {
        unsigned char c = (unsigned char)in[i];
        if (c == '\t') {
            int spaces = tabw - (col % tabw);
            for (int s = 0; s < spaces; ++s) out[w++] = ' ';
            col += spaces;
        } else if (c == '\n') {
            out[w++] = '\n';
            col = 0;
        } else if (c == '\r') {
            // treat CR as carriage return: reset column
            out[w++] = '\r';
            col = 0;
        } else {
            out[w++] = (char)c;
            col += 1;
        }
    }
    out[w] = '\0';
    return w;
}
