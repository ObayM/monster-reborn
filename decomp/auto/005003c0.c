#include "../decomp.h"

/* maps each color byte through the 256-entry fade table chosen by the index, alpha becomes opaque */
GAME_FN(0x5003c0, THISCALL, void, Pixel32_FadeOpaque, (uint8_t *self, uint32_t tableIndex)) {
    uint32_t base = tableIndex << 8;
    uint8_t red = *(uint8_t *)(ADDR(Pixel_MulTable) + base + self[0]);
    uint8_t green = *(uint8_t *)(ADDR(Pixel_MulTable) + base + self[1]);
    uint8_t blue = *(uint8_t *)(ADDR(Pixel_MulTable) + base + self[2]);
    self[0] = red;
    self[1] = green;
    self[3] = 0xff;
    self[2] = blue;
}
