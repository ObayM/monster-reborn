#include "../decomp.h"

/* updates a unit's flag word at +0x24 and increments its counter at +0xb8 */
GAME_FN(0x43c5a0, THISCALL, void, sub_43c5a0_43c5a0, (uint8_t *self, uint32_t p2, uint32_t p3)) {
    uint32_t w, r, a, b;
    if ((uint8_t)p3 != 0) {
        CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, self, 0), 0x10), self, p2);
    }
    w = FIELD(uint16_t, self, 0x24);
    if (((uint8_t)w & 0x3e) == 0x1a) {
        r = 0;
    } else {
        r = CALL_CDECL(0x570560, w & 1, (w >> 1) & 0x1f);
        r = r - 1;
    }
    w = FIELD(uint16_t, self, 0x24);
    r = CALL_CDECL(0x570420, w & 1, (w >> 1) & 0x1f, r);
    p3 = (p3 & 0xffffff00u) | (r != 0 ? 1u : 0u);
    w = FIELD(uint16_t, self, 0x24);
    CALL_THIS(0x43c550, self, w & 1, (w >> 1) & 0x1f, p3);
    a = FIELD(uint16_t, self, 0x24);
    b = FIELD(uint32_t, self, 0xb8) + 1;
    FIELD(uint32_t, self, 0xb8) = b;
    if (((uint8_t)a & 0x3e) != 0x1a) {
        FIELD(uint16_t, self, 0x24) = (uint16_t)((((((b + 0x3ff) << 6) ^ a) & 0x3fc0) ^ a));
    }
}
