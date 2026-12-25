#include "../decomp.h"

/* constructor: calls base ctor, zeroes fields, sets vtable Layout_Vtable; bytes at 0x5c/0x7c get the high byte of `this` (stack garbage in the original) */
GAME_FN(0x41ae80, THISCALL, uint32_t, Layout_Construct, (uint32_t self)) {
    uint8_t hi = (uint8_t)(self >> 24);
    CALL(AssetList_Construct, self);
    FIELD(uint8_t, self, 0x5c) = hi;
    FIELD(uint32_t, self, 0x60) = 0;
    FIELD(uint32_t, self, 0x64) = 0;
    FIELD(uint32_t, self, 0x68) = 0;
    FIELD(uint8_t, self, 0x6c) = 0;
    FIELD(uint32_t, self, 0x78) = 0;
    FIELD(uint32_t, self, 0x74) = 0;
    FIELD(uint32_t, self, 0x70) = 0;
    FIELD(uint8_t, self, 0x7c) = hi;
    FIELD(uint32_t, self, 0x80) = 0;
    FIELD(uint32_t, self, 0x84) = 0;
    FIELD(uint32_t, self, 0x88) = 0;
    FIELD(uint32_t, self, 0) = ADDR(Layout_Vtable);
    return self;
}
