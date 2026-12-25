#include "../decomp.h"

typedef struct LocalStr_560c30 {
    uint8_t ch;       /* 0x00 */
    uint8_t *ptr;     /* 0x04 */
    uint32_t len;     /* 0x08 */
    uint32_t cap;     /* 0x0c */
} LocalStr_560c30;
_Static_assert(offsetof(LocalStr_560c30, ptr) == 4 && offsetof(LocalStr_560c30, len) == 8 && offsetof(LocalStr_560c30, cap) == 0xc, "LocalStr_560c30");

/* builds a temporary string from a string object's contents, then assigns it into the output string */
GAME_FN(0x560c30, CDECLCALL, LocalStr_560c30 *, sub_560c30, (LocalStr_560c30 *out, uint32_t arg2, uint8_t *src)) {
    LocalStr_560c30 tmp;
    uint32_t n, newlen;
    tmp.ch = (uint8_t)arg2;
    tmp.ptr = 0;
    tmp.len = 0;
    tmp.cap = 0;
    CALL(String_AssignFill, &tmp, 1, arg2);
    n = 0xffffffff;
    if (FIELD(uint32_t, src, 8) < 0xffffffffu) {
        n = FIELD(uint32_t, src, 8);
    }
    if (!((0xffffffffu - tmp.len) > n)) {
        CALL(Xlen_5c1ad6);
    }
    if (n != 0) {
        newlen = tmp.len + n;
        if ((uint8_t)CALL(StrBuf_Reserve, &tmp, newlen, 0) != 0) {
            const uint8_t *s = FIELD(uint8_t *, src, 4);
            uint8_t *d;
            uint32_t i;
            if (s == 0) {
                s = (const uint8_t *)0x5da40c;
            }
            d = tmp.ptr + tmp.len;
            for (i = n >> 2; i != 0; i--) {
                *(uint32_t *)d = *(const uint32_t *)s;
                s += 4;
                d += 4;
            }
            for (i = n & 3; i != 0; i--) {
                *d++ = *s++;
            }
            tmp.len = newlen;
            tmp.ptr[newlen] = 0;
        }
    }
    out->ch = tmp.ch;
    out->ptr = 0;
    out->len = 0;
    out->cap = 0;
    CALL(String_AssignSub, out, &tmp, 0, GAME_VAR(uint32_t, 0x5da354));
    if (tmp.ptr != 0) {
        uint8_t c = tmp.ptr[-1];
        if (c != 0 && c != 0xff) {
            tmp.ptr[-1] = (uint8_t)(c - 1);
            return out;
        }
        CALL(sub_54a2d0, tmp.ptr - 1);
    }
    return out;
}
