#include "../decomp.h"

/* returns the result of 0x5498b0 after replacing '?' handling: finds '?' in this+0x7c, writes two marker bytes there and calls 0x5498b0 with string copies; then releases the by-value string argument */
static uint8_t *Str_WritableSlot_481d00(uint8_t *s, uint32_t pos) {
    uint32_t len = FIELD(uint32_t, s, 8);
    uint8_t *p = FIELD(uint8_t *, s, 4);
    if (len < pos || p == NULL) {
        return (uint8_t *)0x5da40c;
    }
    uint8_t c = p[-1];
    if (c != 0 && c != 0xff) {
        CALL_THIS(0x402980, s, len, 0);
    }
    p = FIELD(uint8_t *, s, 4);
    if (p != NULL) {
        p[-1] = 0xff;
    }
    return FIELD(uint8_t *, s, 4) + pos;
}

GAME_FN(0x481d00, THISCALL, uint32_t, sub_481d00, (uint8_t *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    uint8_t *s = self + 0x7c;
    uint32_t src[4];
    uint32_t tmp[4];
    uint8_t ch;
    uint32_t pos, ret;
    uint8_t *p;

    src[0] = a1; src[1] = a2; src[2] = a3; src[3] = a4;
    CALL_THIS(0x403f40, s, src, 0, GAME_VAR(uint32_t, 0x5da354));

    ch = 0x3f;
    pos = CALL_THIS(0x4127a0, s, &ch, 0, 1);
    ret = (uint32_t)(uintptr_t)self;

    if (pos != GAME_VAR(uint32_t, 0x5da354)) {
        p = Str_WritableSlot_481d00(s, pos);
        *p = GAME_VAR(uint8_t, 0x5f33f5);
    }

    tmp[0] = *s; tmp[1] = 0; tmp[2] = 0; tmp[3] = 0;
    CALL_THIS(0x403f40, tmp, s, 0, GAME_VAR(uint32_t, 0x5da354));
    ret = CALL_THIS(0x5498b0, self, tmp[0], tmp[1], tmp[2], tmp[3]);

    if (pos != GAME_VAR(uint32_t, 0x5da354) && ret != 0) {
        uint8_t v;
        p = Str_WritableSlot_481d00(s, pos);
        v = GAME_VAR(uint8_t, 0x5f33f4);
        *p = v;
        tmp[0] = *s; tmp[1] = 0; tmp[2] = 0; tmp[3] = 0;
        CALL_THIS(0x403f40, tmp, s, 0, GAME_VAR(uint32_t, 0x5da354));
        ret = CALL_THIS(0x5498b0, self, tmp[0], tmp[1], tmp[2], tmp[3]);
    }

    CALL_CDECL(0x5416d0, s);

    if (a3 != 0) {
        /* unreachable naming guard */
    }
    if (a2 != 0) {
        uint8_t c = *(uint8_t *)(a2 - 1);
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, a2 - 1);
        } else {
            *(uint8_t *)(a2 - 1) = (uint8_t)(c - 1);
        }
    }
    return ret;
}
