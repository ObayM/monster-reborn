#include "../decomp.h"

/* appends an 8-byte header (this[1], this[2]) plus the *len bytes from src[1] into a new buffer, bumps *len by 8, and swaps the buffer into src */
GAME_FN(0x45cbc0, THISCALL, uint32_t, sub_45cbc0_45cbc0, (uint32_t *self, uint32_t *p2, uint32_t *p3)) {
    uint32_t loc[4];
    uint32_t *buf;
    uint32_t n, i;
    uint32_t *s, *d;
    uint8_t *sb, *db;

    buf = (uint32_t *)CALL_CDECL(0x54a1d0, *p3 + 8);
    loc[1] = (uint32_t)buf;
    loc[0] = 0x5db618;
    loc[3] = (uint32_t)loc;
    loc[2] = (uint32_t)loc;
    buf[0] = self[1];
    buf[1] = self[2];
    n = *p3;
    s = (uint32_t *)p2[1];
    d = buf + 2;
    for (i = n >> 2; i != 0; i--) {
        *d++ = *s++;
    }
    sb = (uint8_t *)s;
    db = (uint8_t *)d;
    for (i = n & 3; i != 0; i--) {
        *db++ = *sb++;
    }
    *p3 = *p3 + 8;
    if (p2 != loc) {
        CALL_THIS(((uint32_t *)*(uint32_t *)p2)[1], p2);
        if (loc[2] != 0) {
            p2[2] = (uint32_t)loc;
            p2[3] = loc[3];
            ((uint32_t *)loc[3])[2] = (uint32_t)p2;
            loc[3] = (uint32_t)p2;
        }
        p2[1] = loc[1];
    }
    loc[0] = 0x5db618;
    if (loc[2] != 0) {
        if (loc[2] == (uint32_t)loc) {
            CALL_CDECL(0x54a2d0, loc[1]);
            return 0;
        }
        ((uint32_t *)loc[2])[3] = loc[3];
        ((uint32_t *)loc[3])[2] = loc[2];
    }
    return 0;
}
