#include "../decomp.h"

/* constructor: base init, lazily creates the shared duel number-font object on first use, then sets defaults */
GAME_FN(0x47c310, THISCALL, uint32_t *, sub_47c310, (uint32_t *self)) {
    uint32_t cnt;
    uint32_t *p;
    uint8_t junk[8];
    uint8_t s1[16];
    uint8_t s2[16];
    uint8_t tmp[16];
    uint32_t a, b;

    CALL_THIS(0x45cf80, self, 1);
    self[4] = 0;
    self[5] = 0x5da720;
    cnt = GAME_VAR(uint32_t, 0x5f33e8);
    GAME_VAR(uint32_t, 0x5f33e8) = cnt + 1;
    if (cnt == 0) {
        p = (uint32_t *)CALL_CDECL(0x54a1d0, 0x8c);
        if (p != NULL) {
            CALL_THIS(0x417f80, p);
            CALL_THIS(0x44c710, (uint8_t *)p + 0x5c);
            p[0] = 0x5da4b0;
            *((uint8_t *)p + 0x6c) = 0;
            p[0x1e] = 0;
            p[0x1d] = 0;
            p[0x1c] = 0;
            CALL_THIS(0x486050, (uint8_t *)p + 0x7c, &junk[0]);
            p[0] = 0x5da45c;
        }
        GAME_VAR(uint32_t *, 0x5f33ec) = p;
        a = CALL_THIS(0x40e960, s1, (const char *)0x5eb7d4, &junk[1]);
        b = CALL_THIS(0x40e960, s2, (const char *)0x5eb5e0, &junk[2]);
        CALL_CDECL(0x40eed0, tmp, b, a);
        CALL_THIS(*(uint32_t *)p[0], p);
        CALL_THIS(0x402850, s2, 1);
        CALL_THIS(0x402850, s1, 1);
    }
    self[6] = 0;
    self[7] = 10;
    self[8] = 0;
    self[9] = 8000;
    self[10] = 0;
    self[11] = 0xffffffff;
    *(uint8_t *)(self + 0xc) = 0;
    self[0xd] = 0x100;
    self[0xe] = 0;
    self[0xf] = 0;
    self[0] = 0x5dbaa4;
    self[3] = 0x180;
    return self;
}
