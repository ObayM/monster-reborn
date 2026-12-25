#include "../pixels.h"

/* packs the three source bytes into a 16-bit 5-6-5 value at dst */
GAME_FN(0x4c77b0, THISCALL, void, Pixel565_From24, (uint16_t *dst, uint8_t *src)) {
    struct color c = { src[2], src[1], src[0] };
    *dst = pack(RGB565, c);
}
