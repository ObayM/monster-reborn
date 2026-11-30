#include "../decomp.h"

/* constructor for a duel-effect object (duelend.txt); builds a string via vtable[0] of its sub-object at +0x18 */
GAME_FN(0x483b10, THISCALL, uint32_t, DuelEffect_Construct_483b10, (uint8_t *self)) {
    uint8_t frame[0x40];
    uint32_t t3[4];
    uint8_t *esi = self + 0x18;
    uint32_t s1, s2, p, vt;
    uint8_t al;

    CALL_THIS(0x45cf80, self, 1);
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x14) = 0;
    CALL_THIS(0x549520, esi);
    FIELD(uint32_t, esi, 0) = 0x5da504;
    CALL_THIS(0x44c710, esi + 0x5c);
    FIELD(uint32_t, esi, 0) = 0x5da4b0;
    FIELD(uint8_t, esi, 0x6c) = 0;
    FIELD(uint32_t, esi, 0x78) = 0;
    FIELD(uint32_t, esi, 0x74) = 0;
    FIELD(uint32_t, esi, 0x70) = 0;
    al = frame[0x12];
    FIELD(uint8_t, esi, 0x7c) = al;
    CALL_THIS(0x402850, esi + 0x7c, 0);
    FIELD(uint32_t, esi, 0) = 0x5da45c;
    FIELD(uint32_t, self, 0) = 0x5dbc48;
    s1 = CALL_THIS(0x40e960, (uint32_t)(uintptr_t)(frame + 0x2c), (const char *)0x5ebd80, (uint32_t)(uintptr_t)(frame + 0x12));
    s2 = CALL_THIS(0x40e960, (uint32_t)(uintptr_t)(frame + 0x1c), (const char *)0x5eb5e0, (uint32_t)(uintptr_t)(frame + 0x13));
    CALL_CDECL(0x40eed0, (uint32_t)(uintptr_t)t3, s2, s1);
    vt = FIELD(uint32_t, esi, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0), esi, t3[0], t3[1], t3[2], t3[3]);
    CALL_THIS(0x402850, (uint32_t)(uintptr_t)(frame + 0x1c), 1);
    p = FIELD(uint32_t, frame, 0x30);
    if (p != 0) {
        uint8_t c = FIELD(uint8_t, p, -1);
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            FIELD(uint8_t, p, -1) = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0xc) = 0xffffffff;
    return (uint32_t)(uintptr_t)self;
}
