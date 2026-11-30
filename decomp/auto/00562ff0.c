#include "../decomp.h"

/* constructor-style initializer for an object with vtable 0x5dccb8; returns this */
GAME_FN(0x562ff0, THISCALL, uint32_t, sub_562ff0_562ff0, (uint32_t self)) {
    uint8_t hb = (uint8_t)(self >> 24);
    FIELD(uint8_t, self, 0x28) = hb;
    FIELD(uint32_t, self, 0x2c) = 0;
    FIELD(uint32_t, self, 0x30) = 0;
    FIELD(uint32_t, self, 0x34) = 0;
    FIELD(uint8_t, self, 0x38) = hb;
    FIELD(uint32_t, self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x40) = 0;
    FIELD(uint32_t, self, 0x44) = 0;
    FIELD(uint8_t, self, 0x48) = hb;
    FIELD(uint32_t, self, 0x4c) = 0;
    FIELD(uint32_t, self, 0x50) = 0;
    FIELD(uint32_t, self, 0x54) = 0;
    FIELD(uint32_t, self, 0x00) = 0x5dccb8;
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint32_t, self, 0x18) = 0x1c;
    FIELD(uint32_t, self, 0x20) = 0x1c;
    FIELD(uint8_t, self, 0x58) = 0;
    FIELD(uint8_t, self, 0x59) = 0;
    FIELD(uint8_t, self, 0x5a) = 0;
    FIELD(uint8_t, self, 0x5b) = 0;
    FIELD(uint32_t, self, 0x24) = 0xffffff;
    FIELD(uint32_t, self, 0x14) = 0xffffffff;
    FIELD(uint32_t, self, 0x04) = 0x280;
    FIELD(uint32_t, self, 0x08) = 2;
    FIELD(uint32_t, self, 0x0c) = 0x1e;
    FIELD(uint32_t, self, 0x64) = 1;
    FIELD(uint32_t, self, 0x5c) = 0;
    FIELD(uint32_t, self, 0x60) = 0;
    FIELD(uint32_t, self, 0x10) = 4;
    FIELD(uint32_t, self, 0x68) = 0;
    FIELD(uint32_t, self, 0x6c) = 0;
    return self;
}
