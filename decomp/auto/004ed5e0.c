#include "../decomp.h"

/* looks up a byte in a table indexed by (*src << 3) & 0xff, and stores its high nibble at dst[2] */
GAME_FN(0x4ed5e0, THISCALL, void, Pixel16A_SetPatternAlpha, (uint8_t *table, uint8_t *dst, uint8_t *src)) {
    uint8_t idx = (uint8_t)(*src << 3);
    uint8_t v = table[idx];
    dst[2] = (uint8_t)(v >> 4);
}
