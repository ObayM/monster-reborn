#include "../decomp.h"

/* advances a packed duel field state: queries two helpers, refreshes the field via 0x43c550, decrements counter at +0xb8 and re-mixes the field bits */
GAME_FN(0x43c660, THISCALL, void, Duel_AdvanceFieldState_43c660, (uint8_t *self)) {
    uint32_t f0 = FIELD(uint16_t, self, 0x24);
    uint32_t f, r, slot, newf;
    int32_t v;
    uint8_t b;

    if ((f0 & 0x3e) == 0x1a) {
        v = 0;
    } else {
        r = CALL_CDECL(0x570560, f0 & 1, (f0 >> 1) & 0x1f);
        v = (int32_t)(r - 1);
    }

    f = FIELD(uint16_t, self, 0x24);
    r = CALL_CDECL(0x570420, f & 1, (f >> 1) & 0x1f, v);
    b = (r != 0) ? 1 : 0;

    f = FIELD(uint16_t, self, 0x24);
    /* original pushes ecx (this) and later overwrites only its low byte */
    slot = ((uint32_t)self & 0xffffff00u) | (uint32_t)b;
    CALL_THIS(0x43c550, self, f & 1, (f >> 1) & 0x1f, slot);

    f = FIELD(uint16_t, self, 0x24);
    {
        int32_t c = FIELD(int32_t, self, 0xb8);
        c = (int32_t)((uint32_t)c - 1u);
        FIELD(int32_t, self, 0xb8) = c;
        if ((f & 0x3e) != 0x1a) {
            newf = ((((uint32_t)c + 0x3ffu) << 6) ^ f) & 0x3fc0u;
            newf ^= f;
            FIELD(uint16_t, self, 0x24) = (uint16_t)newf;
        }
    }
}
