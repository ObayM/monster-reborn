#include "../decomp.h"

/* Compacts a range of 8-byte {char flag; void *ptr} entries: moves [src, end) down to dst, frees leftover tail entries, sets end = new end */
GAME_FN(0x45bb20, THISCALL, char *, Vec8_EraseMove_45bb20, (uint32_t this_, char *dst, char *src)) {
    char *end = GAME_VAR(char *, 0) ; /* placeholder replaced below */
    char *d = dst;
    char *s = src;
    char *tail;
    (void)end;
    end = FIELD(char *, this_, 8);
    while (s != end) {
        if (d != s) {
            uint32_t a = FIELD(uint32_t, d, 4);
            uint32_t b = FIELD(uint32_t, s, 4);
            if (a == b) {
                *d = *s;
                *s = 0;
            } else {
                if (*d != 0) {
                    CALL_CDECL(0x54a2d0, a);
                }
                *d = *s;
                b = FIELD(uint32_t, s, 4);
                *s = 0;
                FIELD(uint32_t, d, 4) = b;
            }
        }
        s += 8;
        d += 8;
    }
    end = FIELD(char *, this_, 8);
    tail = d;
    while (tail != end) {
        if (*tail != 0) {
            CALL_CDECL(0x54a2d0, FIELD(uint32_t, tail, 4));
        }
        tail += 8;
    }
    FIELD(char *, this_, 8) = d;
    return dst;
}
