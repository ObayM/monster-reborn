#include "../decomp.h"

typedef struct BlendColor {
    uint16_t color; /* 0x00 */
    uint8_t level;  /* 0x02 */
    uint8_t pad;    /* 0x03 */
} BlendColor;
_Static_assert(offsetof(BlendColor, color) == 0 && offsetof(BlendColor, level) == 2, "BlendColor");

/* updates a 4-bit blend level and mixes two 16-bit palette-table colors weighted by it */
GAME_FN(0x4e50a0, THISCALL, void *, BlendColor_Step_4e50a0, (BlendColor *self, BlendColor *other)) {
    uint32_t a = ((uint32_t)self->level << 4) & 0xff;
    uint32_t b = ((uint32_t)other->level << 4) & 0xff;
    uint32_t idx = (a << 8) - b;
    uint32_t t = *(const uint8_t *)(uint32_t)(0xa2eef4u + idx);
    uint32_t denom = t + b;
    self->level = (uint8_t)(((t + b) & 0xff) >> 4);
    if (denom != 0) {
        uint32_t q_other = (b * 15u) / denom;
        uint32_t w_other = other->color;
        uint32_t q_self = (t * 15u) / denom;
        uint32_t w_self = self->color;
        uint32_t i1 = ((q_other & 0xff) << 16) + w_other;
        uint32_t i2 = ((q_self & 0xff) << 16) + w_self;
        const uint16_t *tbl = (const uint16_t *)0x62ee04;
        self->color = (uint16_t)(tbl[i1] + tbl[i2]);
    }
    return self;
}
