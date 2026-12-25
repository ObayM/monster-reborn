#include "../decomp.h"

typedef struct MixLevels {
    uint32_t src_level; /* 0x00 */
    uint32_t dst_level; /* 0x04 */
} MixLevels;
_Static_assert(offsetof(MixLevels, src_level) == 0 && offsetof(MixLevels, dst_level) == 4, "MixLevels");

/* blends a 555 pixel into out the same way, both halves through one table */
GAME_FN(0x4ed340, THISCALL, uint32_t, Pixel555_MixTwoAlphas, (MixLevels *self, uint16_t *out, const uint16_t *in)) {
    uint32_t src_level = Pixel_MulTable[(((const uint8_t *)in)[2] + (self->src_level << 4)) << 4];
    uint32_t dst_level = Pixel_MulTable[0xf0 + (self->dst_level << 8)];

    uint32_t src_index = ((src_level & 0xf0) << 12) + *in;
    uint32_t dst_index = ((dst_level & 0xf0) << 12) + *out;

    uint16_t src_part = *(const uint16_t *)(ADDR(Pixel_Scale555) + src_index * 2);
    uint16_t dst_part = *(const uint16_t *)(ADDR(Pixel_Scale555) + dst_index * 2);
    *out = (uint16_t)(src_part + dst_part);
    return (uint32_t)(uintptr_t)out;
}
