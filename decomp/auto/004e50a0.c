#include "../decomp.h"

typedef struct BlendColor {
    uint16_t color; /* 0x00 */
    uint8_t level;  /* 0x02 */
    uint8_t pad;    /* 0x03 */
} BlendColor;
_Static_assert(offsetof(BlendColor, color) == 0 && offsetof(BlendColor, level) == 2, "BlendColor");

/* updates a 4-bit blend level and mixes two 16-bit palette-table colors weighted by it */
GAME_FN(0x4e50a0, THISCALL, void *, Pixel16A_Composite565, (BlendColor *self, BlendColor *other)) {
    uint32_t levelSelf = ((uint32_t)self->level << 4) & 0xff;
    uint32_t levelOther = ((uint32_t)other->level << 4) & 0xff;
    uint32_t weight = ((const uint8_t *)ADDR(Pixel_MulTable))[0xf0 + ((levelSelf << 8) - levelOther)];
    uint32_t total = weight + levelOther;

    self->level = (uint8_t)((total & 0xff) >> 4);
    if (total == 0)
        return self;

    const uint16_t *tbl = (const uint16_t *)ADDR(Pixel_Scale565);
    uint32_t shareOther = (levelOther * 15u) / total;
    uint32_t shareSelf = (weight * 15u) / total;
    self->color = (uint16_t)(tbl[((shareOther & 0xff) << 16) + other->color] + tbl[((shareSelf & 0xff) << 16) + self->color]);
    return self;
}
