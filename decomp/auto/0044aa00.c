#include "../decomp.h"

static void Release_44aa00_helper(uint8_t *p) {
    if (p) {
        uint8_t c = p[-1];
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, (uint32_t)(p - 1));
        } else {
            p[-1] = (uint8_t)(c - 1);
        }
    }
}

/* runs a check/step on a by-value 16-byte argument; returns 0 on success or 0xb on failure, and releases the argument's refcounted pointer */
GAME_FN(0x44aa00, THISCALL, uint32_t, sub_44aa00, (void *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    uint32_t src[4];
    uint32_t copy[4];
    uint32_t t[4];
    uint32_t r;
    int fail = 0;

    src[0] = a1; src[1] = a2; src[2] = a3; src[3] = a4;

    CALL_THIS(0x448b00, copy, src);
    r = CALL_THIS(0x44a920, self, 0, copy[0], copy[1], copy[2], copy[3], 0);

    if (r == 0) {
        uint16_t w = GAME_VAR(uint16_t, 0xa54f3c);
        if (w > 0x50 || w < 0x28 || GAME_VAR(uint16_t, 0xa54f3e) > 0xf || GAME_VAR(uint16_t, 0xa54f40) > 0xf)
            fail = 1;
    } else if (r == 0xb) {
        fail = 1;
    } else {
        CALL_CDECL(0x5bdc50);
        CALL_CDECL(0x5bea80);
        t[0] = src[0] & 0xff;
        t[1] = 0; t[2] = 0; t[3] = 0;
        CALL_THIS(0x403f40, t, src, 0, GAME_VAR(uint32_t, 0x5da354));
        CALL_THIS(0x44a830, self, 0, t[0], t[1], t[2], t[3]);
    }

    Release_44aa00_helper((uint8_t *)src[1]);
    return fail ? 0xb : 0;
}
