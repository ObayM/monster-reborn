#include "../decomp.h"

/* constructor: two bases, then the vtables and its own fields */
GAME_FN(0x447960, THISCALL, uint8_t *, sub_447960, (uint8_t *self)) {
    uint8_t *picture = self + 0x10, unused[2] = { 0 };
    CALL_THIS(0x45cf80, self, 1);
    CALL_THIS(0x549520, picture);
    FIELD(uint8_t, picture, 0x5c) = unused[0];
    FIELD(uint32_t, picture, 0x60) = 0;
    FIELD(uint32_t, picture, 0x64) = 0;
    FIELD(uint32_t, picture, 0x68) = 0;
    FIELD(uint8_t, picture, 0x6c) = 0;
    FIELD(uint32_t, picture, 0x78) = 0;
    FIELD(uint32_t, picture, 0x74) = 0;
    FIELD(uint32_t, picture, 0x70) = 0;
    FIELD(uint8_t, picture, 0x7c) = unused[1];
    FIELD(uint32_t, picture, 0x80) = 0;
    FIELD(uint32_t, picture, 0x84) = 0;
    FIELD(uint32_t, picture, 0x88) = 0;
    FIELD(uint32_t, picture, 0) = 0x5da45c;
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0x9c) = 0x5db008;
    FIELD(uint32_t, self, 0xa8) = 0;
    FIELD(uint32_t, self, 0xa4) = 0;
    FIELD(uint32_t, self, 0xb0) = 0;
    FIELD(uint32_t, self, 0xb8) = 0;
    FIELD(uint8_t, self, 0xc5) = 0;
    FIELD(uint32_t, self, 0) = 0x5dafdc;
    FIELD(uint8_t, self, 0xc0) = 1;
    FIELD(uint8_t, self, 0xc1) = 0;
    FIELD(uint8_t, self, 0xbc) = 0;
    FIELD(uint8_t, self, 0xc2) = 0;
    FIELD(uint8_t, self, 0xbf) = 0;
    FIELD(uint8_t, self, 0xbd) = 0;
    FIELD(uint8_t, self, 0xc3) = 1;
    FIELD(uint8_t, self, 0xc4) = 0;
    return self;
}
