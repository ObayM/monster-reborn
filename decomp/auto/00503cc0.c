#include "../decomp.h"

/* remaps a 16-bit 5-6-5 color through a 256-byte palette selected by the stack argument */
GAME_FN(0x503cc0, THISCALL, uint32_t, Pixel565_FadeChannels, (uint16_t *self, uint32_t param)) {
    uint32_t v = *self;
    uint32_t base = ((uint32_t)(uint8_t)param) << 8;
    const uint8_t *tbl = (const uint8_t *)ADDR(Pixel_MulTable);

    uint32_t idx1 = (v >> 8) & 0xf8u;
    uint32_t t1 = tbl[base + idx1] & 0xf8u;

    uint32_t idx2 = (v >> 3) & 0xfcu;
    uint32_t t2 = tbl[base + idx2] & 0xfcu;

    uint32_t idx3 = ((v & 0xffu) << 3) & 0xffu;
    uint32_t t3 = tbl[base + idx3] >> 3;

    uint32_t result = (((t1 << 5) | t2) << 3) | t3;
    *self = (uint16_t)result;
    return (uint32_t)(uintptr_t)self;
}
