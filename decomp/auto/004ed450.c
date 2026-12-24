#include "../decomp.h"

typedef struct {
    uint16_t v;    /* 0x00 */
    uint8_t b;     /* 0x02 */
} ColorEntry_4ed450;
_Static_assert(offsetof(ColorEntry_4ed450, v) == 0 && offsetof(ColorEntry_4ed450, b) == 2, "ColorEntry_4ed450");

typedef struct {
    uint16_t v;    /* 0x00 */
    uint16_t pad;  /* 0x02 */
    uint32_t a;    /* 0x04 */
    uint32_t b;    /* 0x08 */
} PaletteCtx_4ed450;
_Static_assert(offsetof(PaletteCtx_4ed450, v) == 0 && offsetof(PaletteCtx_4ed450, a) == 4 && offsetof(PaletteCtx_4ed450, b) == 8, "PaletteCtx_4ed450");

/* remaps an input color through two lookup tables and accumulates it into the output color */
GAME_FN(0x4ed450, THISCALL, void, Palette_BlendColor_4ed450, (PaletteCtx_4ed450 *self, uint16_t *out, ColorEntry_4ed450 *in)) {
    uint16_t inVal = in->v;
    if (inVal != self->v) {
        uint32_t idx1 = ((self->a << 4) + (uint32_t)in->b) << 4;
        uint32_t t1 = ((const uint8_t *)0xa2ee04)[idx1];
        uint32_t i1 = ((t1 & 0xf0) << 12) + (uint32_t)inVal;
        uint16_t sum = ((const uint16_t *)0x62ee04)[i1];
        uint32_t t2 = ((const uint8_t *)0xa2eef4)[self->b << 8];
        uint32_t i2 = ((t2 & 0xf0) << 12) + (uint32_t)*out;
        sum = (uint16_t)(sum + ((const uint16_t *)0x62ee04)[i2]);
        *out = sum;
    }
}
