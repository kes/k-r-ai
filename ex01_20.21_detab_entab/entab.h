#ifndef ENTAB_H
#define ENTAB_H

// Convert 'in' into 'out', compressing spaces into the minimum number
// of tabs and spaces to preserve alignment (tab stops every 'tabw' cols).
// 'out' must be large enough. Returns chars written (excluding '\0').
int entab_line(const char *in, char *out, int tabw);

#endif
