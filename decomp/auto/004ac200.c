#include "../decomp.h"

/* Locks the DirectDraw surface (retrying while surface is lost) and caches lpSurface and lPitch */
GAME_FN(0x4ac200, THISCALL, uint32_t, Surface_Lock, (uint8_t *self)) {
    uint32_t desc[27];
    uint32_t obj;
    uint32_t vtable;
    uint32_t r;
    int i;

    if (self[0xc] != 0 && self[0x68] != 0) {
        return 0;
    }
    if (CALL(Surface_GetDirectDraw, self) == 0) {
        return 1;
    }
    for (i = 1; i < 27; i++) {
        desc[i] = 0;
    }
    desc[0] = 0x6c;
    obj = CALL(Surface_GetDirectDraw, self);
    vtable = *(uint32_t *)obj;
    r = CALL_STD(*(uint32_t *)(vtable + 0x64), obj, 0, desc, 0, 0);
    while (r == 0x8876021c) {
        obj = CALL(Surface_GetDirectDraw, self);
        vtable = *(uint32_t *)obj;
        r = CALL_STD(*(uint32_t *)(vtable + 0x64), obj, 0, desc, 0, 0);
    }
    if (r != 0) {
        return 1;
    }
    self[0x28] = 1;
    FIELD(uint32_t, self, 0x10) = desc[9];
    FIELD(uint32_t, self, 0x14) = desc[4];
    return 0;
}
