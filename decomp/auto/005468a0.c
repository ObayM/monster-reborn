#include "../types/picture.h"

/* copies a 24-bit bitmap into 32-bit pixels, bottom row first; 0 when it worked */
GAME_FN(0x5468a0, THISCALL, uint32_t, Picture_To32Bit, (Picture *self, uint8_t *dst, int pitch))
{
    uint8_t *info = (uint8_t *)self->bmp_info;
    if (!info) return 1;
    if (FIELD(uint32_t, info, 0x10) != 0) return 2;
    int bits = FIELD(uint16_t, info, 0xe);
    int w, h;
    VCALL(self, PICTURE_GET_SIZE, &w, &h);
    int stride = (w * bits / 8 + 3) & ~3;
    if (bits != 24) return 3;
    for (int y = h - 1; y >= 0; y--, dst += pitch) {
        uint8_t *from = (uint8_t *)self->bmp_bits + y * stride;
        for (int x = 0; x < w; x++) ((uint32_t *)dst)[x] = *(uint32_t *)(from + x * 3) & 0xffffff;
    }
    return 0;
}
