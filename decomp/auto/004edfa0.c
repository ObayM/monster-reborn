#include "../decomp.h"

static uint8_t Sub4EDFA0_Table(uint32_t idx) {
    return *(const uint8_t *)(uint32_t)(ADDR(Pixel_MulTable) + idx);
}

/* combines two packed color-byte values through palette tables and sets the high byte to 0xFF */
GAME_FN(0x4edfa0, THISCALL, uint32_t, Pixel32_MixBothAlphas, (uint8_t *self, const uint8_t *arg1, uint32_t arg2, uint32_t arg3)) {
    uint32_t i1 = (uint32_t)Sub4EDFA0_Table((((uint32_t)arg1[3]) << 8) + arg2) << 8;
    uint32_t i2 = (uint32_t)Sub4EDFA0_Table((((uint32_t)self[3]) << 8) + arg3) << 8;

    self[2] = (uint8_t)(Sub4EDFA0_Table((uint32_t)arg1[2] + i1) + Sub4EDFA0_Table((uint32_t)self[2] + i2));
    self[1] = (uint8_t)(Sub4EDFA0_Table((uint32_t)arg1[1] + i1) + Sub4EDFA0_Table((uint32_t)self[1] + i2));
    self[0] = (uint8_t)(Sub4EDFA0_Table((uint32_t)arg1[0] + i1) + Sub4EDFA0_Table((uint32_t)self[0] + i2));
    self[3] = 0xff;

    return (uint32_t)self;
}
