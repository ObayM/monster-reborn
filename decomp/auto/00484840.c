#include "../decomp.h"

/* constructor: initialises fields, calls base-style init with a 16-byte by-value arg, sets final vtable */
GAME_FN(0x484840, THISCALL, uint32_t, VolumeSlider_Construct, (uint32_t self)) {
    FIELD(uint32_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x04) = ADDR(SharedRef_MouseVtable);
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x20) = 0;
    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x2c) = 0xffffffff;
    FIELD(uint32_t, self, 0x34) = 0xffffffff;
    FIELD(uint32_t, self, 0x00) = ADDR(ScrollBar_Vtable);
    FIELD(uint32_t, self, 0x28) = 0;
    FIELD(uint8_t, self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x40) = 0x10;
    FIELD(uint32_t, self, 0x44) = 0x10;
    FIELD(uint32_t, self, 0x48) = 0x10;
    FIELD(uint32_t, self, 0x4c) = 0x80;
    FIELD(uint8_t, self, 0x50) = 0;
    FIELD(uint32_t, self, 0x58) = 0;
    FIELD(uint32_t, self, 0x5c) = 0x70;
    FIELD(uint32_t, self, 0x54) = 0;
    uint32_t r = CALL(Mouse_Get);
    CALL(Control_SetMouse, self, 0x5daa58, r, 0, 0);
    FIELD(uint32_t, self, 0x00) = ADDR(VolumeSlider_Vtable);
    return self;
}
