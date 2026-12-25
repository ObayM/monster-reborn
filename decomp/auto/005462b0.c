#include "../decomp.h"

GAME_FN(0x5462b0, THISCALL, uint32_t, Picture_Construct, (uint8_t *self)) {
    FIELD(uint32_t, self, 0) = STR(0x5dc8b4, "PcT");
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 4) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x28) = 0;
    FIELD(uint32_t, self, 0x2c) = 0;
    return (uint32_t)self;
}
