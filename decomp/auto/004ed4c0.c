#include "../decomp.h"

/* looks up two table-based 16-bit remaps and writes their sum when the source word differs from self's word */
GAME_FN(0x4ed4c0, THISCALL, void, Keyed555_MixTwoAlphas, (uint8_t *self, uint8_t *dst, uint8_t *src)) {
    uint16_t src_word = *(uint16_t *)src;
    if (src_word == *(uint16_t *)self) {
        return;
    }

    uint32_t idx1 = ((*(uint32_t *)(self + 4) << 4) + (uint32_t)src[2]) << 4;
    uint32_t table_idx1 =
        ((((uint32_t)((uint8_t *)0x00a2ee04)[idx1] & 0xf0u) << 12) + (uint32_t)src_word);
    uint16_t value1 = ((uint16_t *)0x0082ee04)[table_idx1];

    uint32_t idx2 = *(uint32_t *)(self + 8) << 8;
    uint32_t table_idx2 =
        ((((uint32_t)((uint8_t *)0x00a2eef4)[idx2] & 0xf0u) << 12) +
         (uint32_t)*(uint16_t *)dst);
    uint16_t value2 = ((uint16_t *)0x0082ee04)[table_idx2];

    *(uint16_t *)dst = (uint16_t)(value1 + value2);
}
