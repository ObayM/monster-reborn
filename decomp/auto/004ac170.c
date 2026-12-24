#include "../decomp.h"

/* stores two coords/params, samples a pixel and converts it, caching the converted pixel format value */
GAME_FN(0x4ac170, THISCALL, uint32_t, sub_4ac170, (void *self, uint32_t a, uint32_t b)) {
    uint8_t *p = (uint8_t *)self;
    uint32_t pixel;

    *(uint32_t *)(p + 0x60) = b;
    *(uint8_t *)(p + 0x55) = 1;
    *(uint32_t *)(p + 0x5c) = a;

    pixel = CALL_THIS(0x4aa660, self, (int32_t)a, (int32_t)b);
    pixel = CALL_THIS(0x4aa8d0, self, pixel);

    if (pixel == 0xffffffff) {
        return 0xffffffff;
    }
    *(uint32_t *)(p + 0x64) = pixel;
    return 0;
}
