#include "../decomp.h"

/* copies the low 3 bytes of *src into dst when they differ from this->first 3 bytes */
GAME_FN(0x4c7540, THISCALL, void, CopyRGBIfChanged_4c7540, (uint32_t *self, uint8_t *dst, uint32_t *src)) {
    if ((*src ^ *self) & 0xffffffu) {
        uint8_t b0 = (uint8_t)*src;
        uint8_t b1 = *(uint8_t *)((uint8_t *)src + 1);
        uint8_t b2 = *(uint8_t *)((uint8_t *)src + 2);
        dst[2] = b2;
        dst[1] = b1;
        dst[0] = b0;
    }
}
