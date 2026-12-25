#include "../decomp.h"

/* Compacts 8-byte {char flag; void *ptr} entries: moves [src, end) down to dst, frees the leftover tail, sets the new end */
GAME_FN(0x45bb20, THISCALL, char *, Vector_EraseOwned, (uint32_t self, char *dst, char *src)) {
    char *d = dst;
    char *s = src;
    char *end = FIELD(char *, self, 8);

    while (s != end) {
        if (d != s) {
            uint32_t d_pointer = FIELD(uint32_t, d, 4);
            uint32_t s_pointer = FIELD(uint32_t, s, 4);
            if (d_pointer == s_pointer) {
                *d = *s;
                *s = 0;
            } else {
                if (*d != 0) {
                    CALL(Mem_Free, d_pointer);
                }
                *d = *s;
                s_pointer = FIELD(uint32_t, s, 4);
                *s = 0;
                FIELD(uint32_t, d, 4) = s_pointer;
            }
        }
        s += 8;
        d += 8;
    }

    end = FIELD(char *, self, 8);
    char *tail = d;
    while (tail != end) {
        if (*tail != 0) {
            CALL(Mem_Free, FIELD(uint32_t, tail, 4));
        }
        tail += 8;
    }
    FIELD(char *, self, 8) = d;
    return dst;
}
