#include "../decomp.h"

/* per-frame update: records a stat into a global table, then steps the state machine at +0x18/+0x1c */
GAME_FN(0x43c870, THISCALL, void, Pile_Update, (uint32_t *self)) {
    int32_t v, t;
    uint32_t w, idx, bit;
    uint32_t base = (uint32_t)self;

    CALL(CardView_Update, self);

    v = FIELD(int32_t, base, 0xb8);
    if (v < 0x28) {
        int32_t x = v - 1;
        v = (x + ((x >> 31) & 3)) >> 2;
    } else {
        v = 10;
    }

    w = FIELD(uint16_t, base, 0x24);
    idx = (w >> 1) & 0x1f;
    bit = w & 1;
    if (idx == 0xc) {
        GAME_VAR(int32_t, ADDR(Pile_FusionThickness) + bit * 4) = v;
    } else if (idx == 0xd) {
        GAME_VAR(int32_t, ADDR(Pile_DeckThickness) + bit * 4) = v;
    } else if (idx == 0xe) {
        GAME_VAR(int32_t, ADDR(Pile_GraveThickness) + bit * 4) = v;
    }

    switch (FIELD(int32_t, base, 0x18)) {
    case 6:
        t = FIELD(int32_t, base, 0x1c) - 8;
        FIELD(int32_t, base, 0x1c) = t;
        if (!(t > 0)) {
            FIELD(int32_t, base, 0x18) = 0;
            FIELD(int32_t, base, 0x1c) = 0;
            return;
        }
        break;
    case 7:
        t = FIELD(int32_t, base, 0x1c);
        FIELD(int32_t, base, 0xc) = 0x110;
        t += 0x20;
        FIELD(int32_t, base, 0x1c) = t;
        if (!(t < 0x100)) {
            uint32_t arg = FIELD(uint32_t, base, 0xbc);
            FIELD(int32_t, base, 0x18) = 0;
            FIELD(int32_t, base, 0x1c) = 0;
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, base, 0), 0x10), self, arg);
            FIELD(int32_t, base, 0xc) = 0x100;
            return;
        }
        break;
    case 8:
        t = FIELD(int32_t, base, 0x1c) + 0x20;
        FIELD(int32_t, base, 0x1c) = t;
        if (!(t < 0x100)) {
            FIELD(int32_t, base, 0x18) = 0;
            FIELD(int32_t, base, 0x1c) = 0;
            return;
        }
        break;
    case 9:
        t = FIELD(int32_t, base, 0x1c) - 1;
        FIELD(int32_t, base, 0x1c) = t;
        if (!(t > 0)) {
            FIELD(int32_t, base, 0x18) = 0;
            FIELD(int32_t, base, 0x1c) = 0;
        }
        break;
    default:
        break;
    }
}
