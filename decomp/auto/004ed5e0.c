#include "../decomp.h"

/* looks up a byte in a table indexed by (*src << 3) & 0xff, and stores its high nibble at dst[2] */
GAME_FN(0x4ed5e0, THISCALL, void, Pixel16A_SetPatternAlpha, (uint8_t *table, uint8_t *dst, uint8_t *src)) {
    dst[2] = table[(*src << 3) & 0xff] >> 4;
}
