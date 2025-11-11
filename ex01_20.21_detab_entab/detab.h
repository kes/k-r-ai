// detab.h
#ifndef DETAB_H
#define DETAB_H

// Converts one C string `in` into `out`, replacing tabs with spaces to the next tab stop.
// - `tabw` is the tab width (e.g., 8)
// - `out` must be large enough
// Returns number of chars written (excluding the final '\0').
int detab_line(const char *in, char *out, int tabw);

#endif
