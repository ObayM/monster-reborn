#include "../decomp.h"

/* reads a line from an in-memory text buffer into dst (max size-1 chars); returns 0 on line end, 1 at EOF, 2 if truncated, 3 if no cursor */
GAME_FN(0x543790, THISCALL, uint32_t, TextBuf_ReadLine_543790, (uint32_t self, char *dst, int32_t size)) {
    char *p = FIELD(char *, self, 0x10);
    int32_t n;
    int32_t lim;
    if (p == NULL) {
        return 3;
    }
    if ((uint32_t)p >= FIELD(uint32_t, self, 8) + FIELD(uint32_t, self, 0xc)) {
        return 1;
    }
    n = 0;
    lim = size - 1;
    if (lim > 0) {
        do {
            char c;
            p = FIELD(char *, self, 0x10);
            c = *p;
            if ((c == '\r' && p[1] == '\n') ||
                (uint32_t)p >= FIELD(uint32_t, self, 8) + FIELD(uint32_t, self, 0xc)) {
                *dst = 0;
                FIELD(uint32_t, self, 0x10) = FIELD(uint32_t, self, 0x10) + 2;
                return 0;
            }
            *dst = c;
            dst++;
            n++;
            FIELD(uint32_t, self, 0x10) = FIELD(uint32_t, self, 0x10) + 1;
        } while (n < lim);
    }
    *dst = 0;
    return 2;
}
