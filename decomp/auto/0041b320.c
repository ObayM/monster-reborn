#include "../decomp.h"

/* updates an indicator object based on a tracked value compared against a computed difference */
GAME_FN(0x41b320, THISCALL, void, CardInfo_UpdateScrollBar, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t ptrSlot8 = (uint32_t)(uintptr_t)(frame + 0x8);
    uint32_t ptrSlotC = (uint32_t)(uintptr_t)(frame + 0xc);

    uint8_t *inner = self + 0xc8;
    uint32_t vtbl = FIELD(uint32_t, inner, 0);
    uint32_t obj = CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 8), inner);
    uint32_t vtbl2 = FIELD(uint32_t, (uint8_t *)obj, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl2, 0x38), obj, ptrSlotC, ptrSlot8);

    int32_t diff = (int32_t)(FIELD(uint32_t, self, 0x1c8) - FIELD(uint32_t, self, 0x1c0));
    uint32_t r = CALL(Card_IsMonster, (uint32_t)FIELD(uint16_t, self, 0x14));
    if (r != 0) {
        diff = (int32_t)((uint32_t)diff + (0xffffffffu - FIELD(uint32_t, self, 0x1b8)));
    }
    int32_t val = (int32_t)*(uint32_t *)(frame + 0x8);
    if (val > diff) {
        uint8_t *d = (uint8_t *)FIELD(uint32_t, self, 0x1dc);
        if (FIELD(uint8_t, d, 0x3c) != 1) {
            FIELD(uint8_t, d, 0x3c) = 1;
            FIELD(uint32_t, d, 0x34) = 0xffffffffu;
        }
        uint32_t delta = (uint32_t)val - (uint32_t)diff;
        FIELD(uint32_t, d, 0x58) = 0;
        FIELD(uint32_t, d, 0x5c) = delta;
        FIELD(uint32_t, d, 0x34) = 0xffffffffu;
        uint8_t *d2 = (uint8_t *)FIELD(uint32_t, self, 0x1dc);
        FIELD(uint32_t, d2, 0x54) = 0;
    } else {
        uint8_t *d = (uint8_t *)FIELD(uint32_t, self, 0x1dc);
        if (FIELD(uint8_t, d, 0x3c) != 0) {
            FIELD(uint8_t, d, 0x3c) = 0;
            FIELD(uint32_t, d, 0x34) = 0xffffffffu;
        }
    }
}
