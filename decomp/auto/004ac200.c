#include "../decomp.h"

/* Locks the surface returned by sub_4ac0f0 (retrying while surface is lost) and caches pitch and pointer */
GAME_FN(0x4ac200, THISCALL, uint32_t, sub_4ac200, (uint8_t *self)) {
    uint32_t desc[27];
    uint32_t *obj;
    uint32_t r;
    int i;

    if (self[0xc] != 0 && self[0x68] != 0) {
        return 0;
    }
    if (CALL_THIS(0x4ac0f0, self) == 0) {
        return 1;
    }
    for (i = 1; i < 27; i++) desc[i] = 0;
    desc[0] = 0x6c;
    obj = (uint32_t *)CALL_THIS(0x4ac0f0, self);
    r = CALL_THIS(((uint32_t *)*obj)[0x64 / 4], obj, 0, desc, 0, 0);
    while (r == 0x8876021c) {
        obj = (uint32_t *)CALL_THIS(0x4ac0f0, self);
        r = CALL_THIS(((uint32_t *)*obj)[0x64 / 4], obj, 0, desc, 0, 0);
    }
    if (r != 0) {
        return 1;
    }
    self[0x28] = 1;
    FIELD(uint32_t, self, 0x10) = desc[9];
    FIELD(uint32_t, self, 0x14) = desc[4];
    return 0;
}
