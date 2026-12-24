#include "../decomp.h"

/* parse/process a message buffer; returns 0 on success, 1/2/3 on the various failure stages */
static void ReleaseStr_497360(uint8_t *p) {
    if (p) {
        uint8_t c = p[-1];
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            p[-1] = (uint8_t)(c - 1);
        }
    }
}

GAME_FN(0x497360, THISCALL, uint32_t, sub_497360, (uint32_t this_, uint32_t a1, uint8_t *a2, uint32_t a3, uint32_t a4)) {
    uint32_t obj[0x3510];
    uint32_t *r;
    uint8_t *src;
    uint8_t *dst;
    uint32_t len, i;
    uint32_t local;

    CALL_THIS(0x540e20, obj);
    if (CALL_THIS(0x543170, obj, STACK_ARGS(uint32_t, 0)) != 0) {
        CALL_THIS(0x540e80, obj);
        ReleaseStr_497360(a2);
        return 1;
    }
    r = (uint32_t *)CALL_THIS(0x542220, obj);
    if (CALL_THIS(0x496ab0, this_, r[1], r[2]) != 0) {
        CALL_THIS(0x540e80, obj);
        ReleaseStr_497360(a2);
        return 2;
    }
    if (r[3] == 0) {
        len = r[4];
        src = (uint8_t *)r + 0x18;
        dst = (uint8_t *)CALL_THIS(0x497810, this_);
        for (i = len >> 2; i != 0; i--) {
            *(uint32_t *)dst = *(uint32_t *)src;
            src += 4;
            dst += 4;
        }
        for (i = len & 3; i != 0; i--) {
            *dst++ = *src++;
        }
    } else {
        local = CALL_THIS(0x497810, this_);
        if (CALL_THIS(0x54a000, (uint8_t *)obj + 0x30, (uint8_t *)r + 0x18, &local, r[4], 0) != 0) {
            CALL_THIS(0x540e80, obj);
            ReleaseStr_497360(a2);
            return 3;
        }
    }
    CALL_THIS(0x540e80, obj);
    ReleaseStr_497360(a2);
    return 0;
}
