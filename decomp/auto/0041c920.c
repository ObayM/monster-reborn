#include "../decomp.h"

/* sets up a widget/window object from a parent: stores the parent, queries it, sets size fields, then calls this->vtbl[1](0xba, 0x16c) */
GAME_FN(0x41c920, THISCALL, uint32_t, sub_41c920_41c920, (uint32_t *self, uint32_t *parent)) {
    uint32_t slot;
    uint32_t arg = (uint32_t)parent;
    uint32_t *p;

    self[0x19] = arg;
    p = (uint32_t *)arg;
    CALL_THIS(((uint32_t *)*p)[0x38 / 4], p, &slot, &arg);
    self[0x10] = 0x10;
    self[0x11] = 0x10;
    self[0x12] = 0x10;
    self[0x13] = arg - 0x20;
    self[0x18] = 0x13;
    FIELD(uint8_t, self, 0x50) = 0;
    return CALL_THIS(((uint32_t *)*self)[1], self, 0xba, 0x16c);
}
