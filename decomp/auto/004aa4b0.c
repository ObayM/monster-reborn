#include "../decomp.h"

/* virtual setter: calls vtbl[0xd8](), then vtbl[0xdc](copy of string, c); on success assigns the string to this+0x44 and stores c at this+0x54 */
GAME_FN(0x4aa4b0, THISCALL, uint32_t, sub_4aa4b0, (uint8_t *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)) {
    uint32_t tmp[4];
    uint32_t result;
    uint32_t npos, n, rem, t;
    uint8_t *mem = self + 0x44;
    uint32_t vt = FIELD(uint32_t, self, 0);

    CALL_THIS(FIELD(uint32_t, vt, 0xd8), self);
    CALL(Str_CopyCtor, tmp, STACK_ARGS(uint32_t, 0));
    result = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 0xdc), self, tmp[0], tmp[1], tmp[2], tmp[3], a5);

    if (result == 0) {
        npos = GAME_VAR(uint32_t, String_NoPosition);
        n = a3;
        if (npos < n) n = npos;

        if ((uint32_t)mem == (uint32_t)STACK_ARGS(uint32_t, 0)) {
            if (FIELD(uint32_t, mem, 8) < n) {
                CALL(Xran_5c1d02);
            }
            CALL(Str_Unshare, mem);
            rem = FIELD(uint32_t, mem, 8) - n;
            if (rem < npos) npos = rem;
            if (npos != 0) {
                uint32_t base = n + FIELD(uint32_t, mem, 4);
                CALL(memmove_5c38c0, base, base + npos, rem - npos);
                t = FIELD(uint32_t, mem, 8) - npos;
                if ((uint8_t)CALL(StrBuf_Reserve, mem, t, 0)) {
                    CALL(sub_402960, mem, t);
                }
            }
            CALL(String_Erase, mem, 0, 0);
        } else {
            if (n != 0 && n == a3) {
                uint32_t p = a2;
                if (p == 0) p = String_Empty;
                if (FIELD(uint8_t, p, -1) < 0xfe) {
                    CALL(RefString_Release, mem, 1);
                    p = a2;
                    if (p == 0) p = String_Empty;
                    FIELD(uint32_t, mem, 4) = p;
                    FIELD(uint32_t, mem, 8) = a3;
                    FIELD(uint32_t, mem, 0xc) = a4;
                    FIELD(uint8_t, p, -1) = (uint8_t)(FIELD(uint8_t, p, -1) + 1);
                    goto done;
                }
            }
            if ((uint8_t)CALL(StrBuf_Reserve, mem, n, 1)) {
                uint8_t *src = (uint8_t *)a2;
                uint8_t *dst;
                uint32_t i;
                if (src == 0) src = (uint8_t *)String_Empty;
                dst = (uint8_t *)FIELD(uint32_t, mem, 4);
                for (i = 0; i < n; i++) dst[i] = src[i];
                CALL(sub_402960, mem, n);
            }
        }
done:
        FIELD(uint8_t, self, 0x54) = (uint8_t)a5;
    }

    if (a2 != 0) {
        uint8_t c = FIELD(uint8_t, a2, -1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, a2 - 1);
        } else {
            FIELD(uint8_t, a2, -1) = (uint8_t)(c - 1);
        }
    }
    return result;
}
