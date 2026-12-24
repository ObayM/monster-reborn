#include "../decomp.h"

/* Builds a bust_up/reaction file-name object and hands the resulting object to the manager */
GAME_FN(0x402e00, CDECLCALL, void, sub_402e00, (int32_t param_1, int32_t param_2)) {
    uint32_t obj[4];
    uint32_t tmp20[4];
    uint32_t tmp10[4];
    uint32_t len, i, r1, r2, mem, res, p, s;
    const char *src;
    char *dst;
    uint8_t c;

    obj[0] = 0; obj[1] = 0; obj[2] = 0; obj[3] = 0;
    tmp20[0] = 0; tmp20[1] = 0; tmp20[2] = 0; tmp20[3] = 0;
    tmp10[0] = 0; tmp10[1] = 0; tmp10[2] = 0; tmp10[3] = 0;

    if (param_2 == 0) {
        return;
    }

    if (param_1 == 0) {
        mem = CALL_CDECL(0x54a1d0, 0x18);
        if (mem != 0) {
            CALL_THIS(0x45cf80, mem, 1);
            FIELD(uint32_t, mem, 0x10) = (uint32_t)param_2;
            FIELD(uint32_t, mem, 0x14) = 0;
            FIELD(uint32_t, mem, 0) = 0x5da3fc;
            CALL_CDECL(0x5c03d0, (uint32_t)param_2, 0);
            CALL_CDECL(0x44bad0, mem);
            return;
        }
        CALL_CDECL(0x44bad0, 0);
        return;
    }

    *(uint8_t *)&obj[0] = (uint8_t)param_2;
    CALL_THIS(0x402850, (uint32_t)obj, 0);

    src = (const char *)0x5eb564;
    len = 0;
    while (src[len] != '\0') {
        len++;
    }

    if ((uint8_t)CALL_THIS(0x402980, (uint32_t)obj, len, 1) != 0) {
        dst = (char *)obj[1];
        for (i = 0; i < len; i++) {
            dst[i] = src[i];
        }
        CALL_THIS(0x402960, (uint32_t)obj, len);
    }

    r1 = CALL_CDECL(0x402fb0, (uint32_t)tmp10, (uint32_t)param_1, (uint32_t)(param_1 >> 31), 2);
    r2 = CALL_CDECL(0x404300, (uint32_t)tmp20, r1, 0x5eb55c);
    CALL_THIS(0x404140, (uint32_t)obj, r2, 0, GAME_VAR(uint32_t, 0x5da354));
    CALL_THIS(0x402850, (uint32_t)tmp20, 1);

    p = tmp10[1];
    if (p != 0) {
        c = *(uint8_t *)(p - 1);
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }

    mem = CALL_CDECL(0x54a1d0, 0xbc);
    if (mem != 0) {
        s = obj[1];
        if (s == 0) {
            s = 0x5da40c;
        }
        res = CALL_THIS(0x4166f0, mem, s, (uint32_t)param_2, 1);
    } else {
        res = 0;
    }
    CALL_CDECL(0x44bad0, res);

    p = obj[1];
    if (p != 0) {
        c = *(uint8_t *)(p - 1);
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }
}
