#include "../decomp.h"

/* copies the low 3 bytes of *src to dst when they differ from this key */
GAME_FN(0x4c7570, THISCALL, void, Keyed24_CopyBytewise,
        (const uint32_t *self, uint8_t *dst, const uint32_t *src))
{
    uint32_t color = *src;
    if ((color ^ *self) & 0xffffff) {
        dst[0] = (uint8_t)color;
        dst[1] = (uint8_t)(color >> 8);
        dst[2] = (uint8_t)(color >> 16);
    }
}
