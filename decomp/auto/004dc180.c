#include "../decomp.h"

/* blends src with self bytewise through two 256-entry rows of the table at Pixel_MulTable, and stores an alpha of 0 */
GAME_FN(0x4dc180, THISCALL, void, Pixel32_MixScaled, (uint8_t *self, uint8_t *src, int32_t src_level, int32_t self_level)) {
    const uint8_t *table = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t src_off = (uint32_t)src_level << 8;
    uint32_t self_off = (uint32_t)self_level << 8;
    self[2] = (uint8_t)(table[src_off + src[2]] + table[self_off + self[2]]);
    self[1] = (uint8_t)(table[src_off + src[1]] + table[self_off + self[1]]);
    self[0] = (uint8_t)(table[src_off + src[0]] + table[self_off + self[0]]);
    self[3] = 0;
}
