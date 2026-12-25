#include "../decomp.h"

/* constructor: calls base ctor, stores the top byte of `this` at 0x5c (a quirk of the original), zeroes three fields, sets vtable */
GAME_FN(0x55ff10, THISCALL, uint32_t, SoundList_Construct, (uint32_t *self)) {
    CALL(AssetList_Construct, self);
    FIELD(uint8_t, self, 0x5c) = (uint8_t)((uint32_t)self >> 24);
    FIELD(uint32_t, self, 0x60) = 0;
    FIELD(uint32_t, self, 0x64) = 0;
    FIELD(uint32_t, self, 0x68) = 0;
    FIELD(uint32_t, self, 0) = ADDR(SoundList_Vtable);
    return (uint32_t)self;
}
