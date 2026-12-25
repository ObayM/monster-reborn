#include "../decomp.h"

/* reads one whitespace-delimited token from *pp into a new string at out; a flagged lead byte (table bit 4) makes the next byte be taken unconditionally */
GAME_FN(0x560700, CDECLCALL, uint32_t, Token_Read, (uint8_t *out, uint8_t **pp)) {
    struct {
        uint8_t a;      /* 0x00 */
        uint8_t *ptr;   /* 0x04 */
        uint32_t len;   /* 0x08 */
        uint32_t cap;   /* 0x0c */
    } s;
    uint32_t esc = 0;
    uint32_t n;
    uint8_t c;

    s.a = (uint8_t)(uintptr_t)pp;
    s.ptr = 0;
    s.len = 0;
    s.cap = 0;

    for (;;) {
        c = **pp;
        if (esc) {
            if ((uint32_t)(GAME_VAR(uint32_t, String_NoPosition) - s.len) < 2)
                CALL(Xlen_5c1ad6);
            n = s.len + 1;
            if ((uint8_t)CALL(StrBuf_Reserve, &s, n, 0)) {
                s.ptr[s.len] = c;
                s.len = n;
                s.ptr[n] = 0;
            }
            esc = 0;
            (*pp)++;
            continue;
        }
        if (c == 0x20 || c == 9 || c == 0 || c == 10 || c == 0xd)
            break;
        if (GAME_VAR(uint8_t, 0xa59841 + c) & 4)
            esc = 1;
        if ((uint32_t)(GAME_VAR(uint32_t, String_NoPosition) - s.len) < 2)
            CALL(Xlen_5c1ad6);
        n = s.len + 1;
        if ((uint8_t)CALL(StrBuf_Reserve, &s, n, 0)) {
            s.ptr[s.len] = c;
            s.len = n;
            s.ptr[n] = 0;
        }
        (*pp)++;
    }

    out[0] = s.a;
    FIELD(uint32_t, out, 4) = 0;
    FIELD(uint32_t, out, 8) = 0;
    FIELD(uint32_t, out, 0xc) = 0;
    CALL(String_AssignSub, out, &s, 0, GAME_VAR(uint32_t, String_NoPosition));

    if (s.ptr != 0) {
        uint8_t r = s.ptr[-1];
        if (r == 0 || r == 0xff) {
            CALL(Mem_Free, s.ptr - 1);
        } else {
            s.ptr[-1] = (uint8_t)(r - 1);
        }
    }
    return (uint32_t)out;
}
