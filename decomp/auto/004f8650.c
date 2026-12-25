#include "../decomp.h"

/* maps each color byte through the 256-entry table for the given fade level, reading all three first */
GAME_FN(0x4f8650, THISCALL, void, Pixel24_FadeBgr, (uint8_t *self, uint32_t tableIndex)) {
    const uint8_t *table = Pixel_MulTable + (tableIndex << 8);
    uint8_t new2 = table[self[2]];
    uint8_t new1 = table[self[1]];
    uint8_t new0 = table[self[0]];

    self[1] = new1;
    self[0] = new0;
    self[2] = new2;
}
