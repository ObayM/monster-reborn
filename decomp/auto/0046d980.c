#include "../decomp.h"

/* sets up a slot's state from the table entry at (base + idx), then updates the per-slot flag */
GAME_FN(0x46d980, THISCALL, void, TrunkPanel_FillRow, (uint8_t *self, int32_t idx)) {
    uint32_t base = CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, self, 0x10), 0x2c), self + 0x10);
    uint8_t *obj = FIELD(uint8_t *, self, 0x228);
    uint32_t off = (base + idx) * 0x10;
    uint8_t *entry = FIELD(uint8_t *, FIELD(uint8_t *, obj, 0xe4) + off, 4);
    uint32_t val = FIELD(uint32_t, entry, 0);
    uint8_t *tgt = FIELD(uint8_t *, FIELD(uint8_t *, obj, 0x54) + idx * 0x10, 4);
    FIELD(uint32_t, tgt, 0x50) = val;
    FIELD(uint32_t, tgt, 0x14) = val;

    obj = FIELD(uint8_t *, self, 0x228);
    tgt = FIELD(uint8_t *, FIELD(uint8_t *, obj, 0x54) + idx * 0x10, 4);
    FIELD(uint8_t, tgt, 4) = 1;

    obj = FIELD(uint8_t *, self, 0x228);
    entry = FIELD(uint8_t *, FIELD(uint8_t *, obj, 0xe4) + off, 4);
    tgt = FIELD(uint8_t *, FIELD(uint8_t *, obj, 0x54) + idx * 0x10, 4);
    FIELD(uint32_t, tgt, 0x4c) = FIELD(uint32_t, entry, 4);

    obj = FIELD(uint8_t *, self, 0x228);
    entry = FIELD(uint8_t *, FIELD(uint8_t *, obj, 0xe4) + off, 4);
    CALL(TrunkPanel_SetCount, self, idx, FIELD(uint32_t, entry, 4));

    obj = FIELD(uint8_t *, self, 0x228);
    entry = FIELD(uint8_t *, FIELD(uint8_t *, obj, 0xe4) + off, 4);
    int32_t r = (int32_t)CALL(Card_GetLimit, FIELD(uint32_t, entry, 0));
    if (r == 3) {
        FIELD(uint8_t, self, idx * 0xd8 + 0x455c) = 0;
        return;
    }
    FIELD(uint8_t, self, idx * 0xd8 + 0x455c) = 1;
    CALL(Label_SetCell, self + idx * 0xd8 + 0x4558, r);
}
