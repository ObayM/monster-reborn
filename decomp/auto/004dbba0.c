#include "../decomp.h"

/* adds two 3-byte values (self and src) bytewise via the 64K lookup table at Pixel_MulTable, using the levels as high index bytes */
GAME_FN(0x4dbba0, THISCALL, uint32_t, Pixel24_MixScaledBgr, (uint8_t *self, const uint8_t *src, int32_t src_level, int32_t self_level)) {
    const uint8_t *table = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t src_off = (uint32_t)src_level << 8;
    uint32_t self_off = (uint32_t)self_level << 8;

    uint8_t byte1 = (uint8_t)(table[src_off + src[1]] + table[self_off + self[1]]);
    uint8_t byte2 = (uint8_t)(table[src_off + src[2]] + table[self_off + self[2]]);
    uint8_t byte0 = (uint8_t)(table[src_off + src[0]] + table[self_off + self[0]]);

    self[1] = byte1;
    self[0] = byte0;
    self[2] = byte2;
    return (uint32_t)(uintptr_t)self;
}
