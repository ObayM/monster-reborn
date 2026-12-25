#include "../decomp.h"

/* a 24-bit source pixel, split into the color word and its third byte */
typedef struct {
    uint16_t color; /* 0x00 */
    uint8_t byte;   /* 0x02 */
} SrcPixel24;
_Static_assert(offsetof(SrcPixel24, color) == 0 && offsetof(SrcPixel24, byte) == 2, "SrcPixel24");

/* the "this" of the keyed 555 routine: the key color and two blend levels */
typedef struct {
    uint16_t key;    /* 0x00 */
    uint16_t pad;    /* 0x02 */
    uint32_t level;  /* 0x04 */
    uint32_t level2; /* 0x08 */
} KeyedBlendCtx;
_Static_assert(offsetof(KeyedBlendCtx, level) == 4 && offsetof(KeyedBlendCtx, level2) == 8, "KeyedBlendCtx");

/* the precomputed blend results, indexed by the multiply result's high nibble and the color */
#define BLEND_TABLE ((const uint16_t *)ADDR(Pixel_Scale555))

/* remaps the source pixel through two blend tables and writes the sum of both to the destination */
GAME_FN(0x4ed4c0, THISCALL, void, Keyed555_MixTwoAlphas, (KeyedBlendCtx *self, uint16_t *out, SrcPixel24 *src)) {
    if (src->color == self->key) return;

    uint32_t mul = Pixel_MulTable[((self->level << 4) + src->byte) << 4];
    uint16_t srcPart = BLEND_TABLE[((mul & 0xf0) << 12) + src->color];

    uint32_t mulOut = Pixel_MulTable[0xf0 + (self->level2 << 8)];
    *out = srcPart + BLEND_TABLE[((mulOut & 0xf0) << 12) + *out];
}
