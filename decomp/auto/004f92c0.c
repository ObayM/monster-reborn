#include "../decomp.h"

/* maps each color byte through the 256-entry table for the given fade level, alpha becomes 0 */
GAME_FN(0x4f92c0, THISCALL, void, Pixel32_Fade, (uint8_t *self, int32_t tableIndex)) {
    const uint8_t *table = Pixel_MulTable + ((uint32_t)tableIndex << 8);
    self[0] = table[self[0]];
    self[1] = table[self[1]];
    self[2] = table[self[2]];
    self[3] = 0;
}
