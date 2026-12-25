/* Alpha mixing one pixel into another */
#include "../types/pixel.h"
#include "../pixels.h"

/* blends a 16-bit pixel at dst with src, the opacity coming from the alpha byte beside the source pixel */
GAME_FN(0x4c8440, THISCALL, uint32_t, Pixel565_MixOwnAlpha, (uint16_t *dst, uint16_t *src, int32_t level)) {
    uint8_t own = *((uint8_t *)src + 2);
    uint32_t idx = ((uint32_t)own + ((uint32_t)level << 4)) << 4;
    uint32_t alpha = ((uint32_t)TAB8(MUL_TABLE, idx) & 0xf0) << 12;
    uint32_t dst_lookup = (alpha ^ 0xf0000) + (uint32_t)*dst;
    uint32_t src_lookup = (uint32_t)*src + alpha;
    uint16_t mixed = (uint16_t)(GAME_VAR(uint16_t, TABLE_565 + dst_lookup * 2) + GAME_VAR(uint16_t, TABLE_565 + src_lookup * 2));
    *dst = mixed;
    return (uint32_t)dst;
}

/* Blends one 555 source pixel over *self, with the mix level from the multiply table keyed by the source's own alpha byte and the index. */
GAME_FN(0x4c84a0, THISCALL, uint32_t, Pixel555_MixOwnAlpha, (uint16_t *self, uint16_t *src, uint32_t index)) {
    uint8_t alpha = ((const uint8_t *)src)[2];
    uint8_t levelByte = TAB8(MUL_TABLE, ((index << 4) + alpha) << 4);
    uint32_t level = (levelByte & 0xf0) << 12;

    *self = mix16(TABLE_555, *src, *self, level);
    return (uint32_t)(uintptr_t)self;
}

/* moves each of the 3 bytes one step toward the source, through a table indexed by src - 2*self */
GAME_FN(0x4d1f10, THISCALL, uint8_t *, Pixel24_StepTowards, (uint8_t *self, uint8_t *src, uint32_t unused)) {
    uint32_t old0 = self[0];
    uint32_t goal0 = src[0];
    uint8_t step0 = *(uint8_t *)(uintptr_t)(ADDR(Pixel_DiffTable) + (goal0 - old0 * 2));
    uint32_t old1 = self[1];
    self[0] = (uint8_t)(step0 + old0);
    uint32_t goal1 = src[1];
    uint8_t step1 = *(uint8_t *)(uintptr_t)(ADDR(Pixel_DiffTable) + (goal1 - old1 * 2));
    uint32_t old2 = self[2];
    self[1] = (uint8_t)(step1 + old1);
    uint32_t goal2 = src[2];
    uint8_t step2 = *(uint8_t *)(uintptr_t)(ADDR(Pixel_DiffTable) + (goal2 - old2 * 2));
    self[2] = (uint8_t)(step2 + old2);
    (void)unused;
    return self;
}

/* packs masked red, green and blue components into a 16-bit 565 color */
GAME_FN(0x4d3420, THISCALL, void, Pixel565_Set, (uint16_t *dst, uint8_t r, uint8_t g, uint8_t b)) {
    *dst = (uint16_t)((((r & 0xf8) << 5 | (g & 0xfc)) << 3) | (b >> 3));
}

/* packs three masked 8-bit components into a 16-bit 555 color value */
GAME_FN(0x4d3bd0, THISCALL, void, Pixel555_Set, (uint16_t *self, uint8_t r, uint8_t g, uint8_t b)) {
    *self = (uint16_t)(((r & 0xf8) << 5 | (g & 0xf8)) << 2 | (b >> 3));
}

/* blends a 16-bit pixel toward another through a table picked by the alpha nibble */
GAME_FN(0x4d6030, THISCALL, void, Pixel565_Mix, (uint16_t *dst, uint16_t *src, uint32_t alpha)) {
    const uint16_t *table = (const uint16_t *)ADDR(Pixel_Scale565);

    if (*dst != *src) {
        uint32_t a = (alpha & 0xf0) << 12;
        uint32_t d = *dst;
        uint32_t s = *src;
        uint16_t lo = table[(a ^ 0xf0000) + d];
        uint16_t hi = table[s + a];
        *dst = (uint16_t)(lo + hi);
    }
}

/* blends a 16-bit pixel toward another through a table picked by the selector nibble */
GAME_FN(0x4d65a0, THISCALL, uint32_t, Pixel555_Mix, (uint16_t *self, const uint16_t *other, uint32_t selector)) {
    const uint16_t *table = (const uint16_t *)ADDR(Pixel_Scale555);
    uint16_t a = *self;
    uint16_t b = *other;

    if (a != b) {
        uint32_t base = (selector & 0xf0) << 12;
        *self = (uint16_t)(table[(base ^ 0xf0000) + a] + table[base + b]);
    }
    return (uint32_t)(uintptr_t)self;
}

/* adds per-channel deltas from a table selected by level to a 3-byte color */
GAME_FN(0x4d6be0, THISCALL, uint32_t, Pixel24_Mix,
        (uint8_t *self, const uint8_t *other, uint32_t level))
{
    const uint8_t *table = (const uint8_t *)ADDR(Pixel_DiffTable);
    uint32_t base = level << 9;
    uint32_t idx;

    idx = base + ((uint32_t)other[2] - (uint32_t)self[2]);
    self[2] = (uint8_t)(self[2] + table[idx]);

    idx = base + ((uint32_t)other[1] - (uint32_t)self[1]);
    self[1] = (uint8_t)(self[1] + table[idx]);

    idx = base + ((uint32_t)other[0] - (uint32_t)self[0]);
    self[0] = (uint8_t)(self[0] + table[idx]);

    return (uint32_t)(uintptr_t)self;
}

/* blends the color bytes of a 4-byte pixel toward another through a table, then clears the fourth byte */
GAME_FN(0x4d7790, THISCALL, uint32_t, Pixel32_Mix, (uint8_t *self, const uint8_t *other, uint32_t level)) {
    const uint8_t *table = (const uint8_t *)ADDR(Pixel_DiffTable);
    uint32_t base = level << 9;

    self[2] = (uint8_t)(self[2] + table[base + other[2] - self[2]]);
    self[1] = (uint8_t)(self[1] + table[base + other[1] - self[1]]);
    uint8_t new0 = (uint8_t)(self[0] + table[base + other[0] - self[0]]);
    self[3] = 0;
    self[0] = new0;

    return (uint32_t)(uintptr_t)self;
}

/* blends the color bytes of a 4-byte pixel toward another through a table, then clears the fourth byte */
GAME_FN(0x4d7df0, THISCALL, uint32_t, Pixel32_MixBgr, (uint8_t *self, const uint8_t *src, int32_t level)) {
    const uint8_t *table = (const uint8_t *)ADDR(Pixel_DiffTable);
    uint32_t base = (uint32_t)level << 9;

    self[0] = (uint8_t)(self[0] + table[base + src[0] - self[0]]);
    self[1] = (uint8_t)(self[1] + table[base + src[1] - self[1]]);
    uint8_t new2 = (uint8_t)(self[2] + table[base + src[2] - self[2]]);
    self[3] = 0;
    self[2] = new2;

    return (uint32_t)(uintptr_t)self;
}

/* stores three byte values into the pixel's color channels */
GAME_FN(0x4d9c90, THISCALL, void, Pixel24_Set, (uint8_t *self, uint8_t a, uint8_t b, uint8_t c)) {
    self[0] = a;
    self[1] = b;
    self[2] = c;
}

/* stores three color bytes into offsets 2, 1, and 0 of a pixel */
GAME_FN(0x4db580, THISCALL, void, Pixel24_SetReversed, (uint8_t *self, uint8_t a, uint8_t b, uint8_t c)) {
    self[2] = a;
    self[1] = b;
    self[0] = c;
}

/* blends three bytes of this with another buffer via a 64K lookup table */
GAME_FN(0x4db5a0, THISCALL, uint8_t *, Pixel24_MixScaled, (uint8_t *self, uint8_t *other, uint32_t scale1, uint32_t scale2)) {
    const uint8_t *tbl = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t offOther = scale1 << 8;
    uint32_t offSelf = scale2 << 8;

    /* read both pixels in full before writing, they may overlap */
    uint8_t self0 = self[0], self1 = self[1], self2 = self[2];
    uint8_t other0 = other[0], other1 = other[1], other2 = other[2];

    uint8_t green = (uint8_t)(tbl[offOther + other1] + tbl[offSelf + self1]);
    uint8_t red = (uint8_t)(tbl[offOther + other0] + tbl[offSelf + self0]);
    uint8_t blue = (uint8_t)(tbl[offOther + other2] + tbl[offSelf + self2]);

    self[1] = green;
    self[2] = blue;
    self[0] = red;
    return self;
}

/* adds two 3-byte values (self and src) bytewise via the 64K lookup table at Pixel_MulTable, using the levels as high index bytes */
GAME_FN(0x4dbba0, THISCALL, uint32_t, Pixel24_MixScaledBgr, (uint8_t *self, const uint8_t *src, int32_t src_level, int32_t self_level)) {
    const uint8_t *table = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t src_off = (uint32_t)src_level << 8;
    uint32_t self_off = (uint32_t)self_level << 8;

    uint8_t byte1 = (uint8_t)(table[src_off + src[1]] + table[self_off + self[1]]);
    uint8_t byte2 = (uint8_t)(table[src_off + src[2]] + table[self_off + self[2]]);
    uint8_t byte0 = (uint8_t)(table[src_off + src[0]] + table[self_off + self[0]]);

    self[1] = byte1;
    self[0] = byte0;
    self[2] = byte2;
    return (uint32_t)(uintptr_t)self;
}

/* blends src with self bytewise through two 256-entry rows of the table at Pixel_MulTable, and stores an alpha of 0 */
GAME_FN(0x4dc180, THISCALL, void, Pixel32_MixScaled, (uint8_t *self, uint8_t *src, int32_t src_level, int32_t self_level)) {
    const uint8_t *table = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t src_off = (uint32_t)src_level << 8;
    uint32_t self_off = (uint32_t)self_level << 8;
    self[2] = (uint8_t)(table[src_off + src[2]] + table[self_off + self[2]]);
    self[1] = (uint8_t)(table[src_off + src[1]] + table[self_off + self[1]]);
    self[0] = (uint8_t)(table[src_off + src[0]] + table[self_off + self[0]]);
    self[3] = 0;
}

/* mixes three bytes of *self with *src through two 256-byte tables selected by args a and b */
GAME_FN(0x4dc750, THISCALL, void, Pixel32_MixScaledBgr, (uint8_t *self, const uint8_t *src, uint32_t a, uint32_t b)) {
    const uint8_t *table = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t rowA = a << 8;
    uint32_t rowB = b << 8;
    uint8_t dest1 = self[1];

    self[0] = (uint8_t)(table[rowA + src[0]] + table[rowB + self[0]]);
    uint8_t dest2 = self[2];
    self[1] = (uint8_t)(table[rowA + src[1]] + table[rowB + dest1]);
    self[2] = (uint8_t)(table[rowA + src[2]] + table[rowB + dest2]);
    self[3] = 0;
}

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

/* linearly blends two 16-bit values from `other` and `self` by weights in the 0..15 range,
 * and renormalizes the offset-2 byte through a 65536-entry table */
GAME_FN(0x4e5820, THISCALL, uint8_t *, Pixel16A_Composite555, (uint8_t *self, uint8_t *other)) {
    uint32_t selfWeight = ((uint32_t)self[2] << 4) & 0xff;
    uint32_t otherWeight = ((uint32_t)other[2] << 4) & 0xff;
    uint32_t scale = *(const uint8_t *)(uintptr_t)(0xa2eef4u + (selfWeight << 8) - otherWeight);
    uint32_t total = scale + otherWeight;

    self[2] = (uint8_t)(((scale + otherWeight) & 0xff) >> 4);
    if (total != 0) {
        int32_t otherPart = (int32_t)(15u * otherWeight) / (int32_t)total;
        uint32_t i1 = (((uint32_t)otherPart & 0xff) << 16) + (uint32_t)*(const uint16_t *)other;
        int32_t selfPart = (int32_t)(15u * scale) / (int32_t)total;
        uint32_t i2 = (((uint32_t)selfPart & 0xff) << 16) + (uint32_t)*(const uint16_t *)self;
        *(uint16_t *)self = *(const uint16_t *)(uintptr_t)(ADDR(Pixel_Scale555) + i1 * 2)
                          + *(const uint16_t *)(uintptr_t)(ADDR(Pixel_Scale555) + i2 * 2);
    }
    return self;
}

/* blends two RGBA-like byte tuples in place using the 256x256 scaling table */
GAME_FN(0x4e5e40, THISCALL, uint8_t *, Pixel32_Composite, (uint8_t *self, uint8_t *other)) {
    const uint8_t *table = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t selfAlpha = self[3];
    uint32_t otherAlpha = other[3];
    uint32_t keptAlpha = table[(selfAlpha << 8) + 255u - otherAlpha];
    uint32_t alpha = otherAlpha + keptAlpha;

    self[3] = (uint8_t)alpha;
    if (alpha == 0) {
        return self;
    }

    uint32_t rowOther = ((otherAlpha * 255u) / alpha) << 8;
    uint32_t rowSelf = ((keptAlpha * 255u) / alpha) << 8;

    uint32_t self2 = self[2];
    uint32_t other2 = other[2];
    uint8_t out2 = (uint8_t)(table[rowOther + other2] + table[rowSelf + self2]);

    uint32_t self1 = self[1];
    self[2] = out2;
    uint32_t other1 = other[1];
    uint8_t out1 = (uint8_t)(table[rowOther + other1] + table[rowSelf + self1]);

    uint32_t self0 = self[0];
    self[1] = out1;
    uint32_t other0 = other[0];
    uint8_t out0 = (uint8_t)(table[rowOther + other0] + table[rowSelf + self0]);

    self[3] = 0xff;
    self[0] = out0;
    return self;
}

/* blends the RGBA bytes of self toward other using the game's 256x256 weighting table */
GAME_FN(0x4e6470, THISCALL, uint8_t *, Pixel32_CompositeBgr, (uint8_t *self, uint8_t *other)) {
    const uint8_t *table = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t selfAlpha = self[3];
    uint32_t otherAlpha = other[3];
    uint32_t keptAlpha = table[(selfAlpha << 8) + 255u - otherAlpha];
    uint32_t alpha = keptAlpha + otherAlpha;

    self[3] = (uint8_t)alpha;
    if (alpha != 0) {
        uint32_t rowOther = ((otherAlpha * 255u) / alpha) << 8;
        uint32_t rowSelf = ((keptAlpha * 255u) / alpha) << 8;

        uint32_t self0 = self[0];
        uint32_t other0 = other[0];
        uint8_t out0 = (uint8_t)(table[rowOther + other0] + table[rowSelf + self0]);

        uint32_t self1 = self[1];
        self[0] = out0;
        uint32_t other1 = other[1];
        uint8_t out1 = (uint8_t)(table[rowOther + other1] + table[rowSelf + self1]);

        uint32_t self2 = self[2];
        self[1] = out1;
        uint32_t other2 = other[2];
        uint8_t out2 = (uint8_t)(table[rowOther + other2] + table[rowSelf + self2]);

        self[3] = 0xff;
        self[2] = out2;
    }
    return self;
}

/* mixes *in through two 16-bit lookup tables into *out unless *in's first word equals self's */
GAME_FN(0x4ed1d0, THISCALL, void, Keyed555_MixOwnAlpha, (uint8_t *self, uint16_t *out, const uint8_t *in))
{
    const uint8_t *alpha_table = (const uint8_t *)ADDR(Pixel_MulTable);
    const uint16_t *mix_table = (const uint16_t *)ADDR(Pixel_Scale555);

    uint16_t color = *(const uint16_t *)in;
    if (color == *(const uint16_t *)self)
        return;

    uint32_t alpha = FIELD(uint32_t, self, 4);
    uint32_t blue = in[2];
    uint32_t index = ((alpha << 4) + blue) << 4;
    uint32_t weight = (uint32_t)(alpha_table[index] & 0xf0u) << 12;

    uint16_t dst = *out;
    uint32_t faded = (weight ^ 0xf0000u) + (uint32_t)dst;
    uint32_t full = weight + (uint32_t)color;
    *out = (uint16_t)(mix_table[faded] + mix_table[full]);
}

typedef struct ColorKey {
    uint32_t key;    /* 0x00 */
    uint32_t table;  /* 0x04 */
} ColorKey;
_Static_assert(offsetof(ColorKey, key) == 0 && offsetof(ColorKey, table) == 4, "ColorKey");

/* applies a per-channel palette delta to 3 bytes of out when the key's low 24 bits differ from in's */
GAME_FN(0x4ed240, THISCALL, void, Keyed24_MixOwnAlpha, (ColorKey *self, uint8_t *out, const uint8_t *in)) {
    if ((*(const uint32_t *)in ^ self->key) & 0xffffff) {
        uint32_t row = (uint32_t)Pixel_MulTable[self->table + (in[3] << 8)] << 9;
        uint8_t old = out[2];
        out[2] = *(const uint8_t *)(ADDR(Pixel_DiffTable) + row + (uint32_t)in[2] - old) + old;
        row += ADDR(Pixel_DiffTable);
        old = out[1];
        out[1] = *(const uint8_t *)(row + (uint32_t)in[1] - old) + old;
        old = out[0];
        out[0] = *(const uint8_t *)(row + (uint32_t)in[0] - old) + old;
    }
}

/* the two blend levels the MixTwoAlphas routines take as their "this" */
typedef struct MixLevels {
    uint32_t level1;        /* 0x00 */
    uint32_t level2;        /* 0x04 */
} MixLevels;

/* Combines two 16-bit pixels through byte-indexed lookup tables and stores the 16-bit sum in the first. */
GAME_FN(0x4ed2d0, THISCALL, uint32_t, Pixel565_MixTwoAlphas, (MixLevels *levels, void *dst, void *src)) {
    uint8_t *src_bytes = src;
    uint16_t *dst_pixel = dst;

    uint32_t level1 = levels->level1 << 4;
    uint32_t level2 = levels->level2 << 8;
    uint16_t src_word = *(const uint16_t *)src_bytes;
    uint16_t dst_word = *dst_pixel;

    uint32_t mixed_src = (Pixel_MulTable[(src_bytes[2] + level1) << 4] & 0xf0) << 12;
    uint32_t mixed_dst = (Pixel_MulTable[0xf0 + level2] & 0xf0) << 12;

    uint16_t sum = Pixel_Scale565[mixed_src + src_word];
    sum += Pixel_Scale565[mixed_dst + dst_word];
    *dst_pixel = sum;
    return (uint32_t)(uintptr_t)dst;
}

typedef struct MixTwoAlphas_MixLevels {
    uint32_t src_level; /* 0x00 */
    uint32_t dst_level; /* 0x04 */
} MixTwoAlphas_MixLevels;
_Static_assert(offsetof(MixTwoAlphas_MixLevels, src_level) == 0 && offsetof(MixTwoAlphas_MixLevels, dst_level) == 4, "MixLevels");

/* blends a 555 pixel into out the same way, both halves through one table */
GAME_FN(0x4ed340, THISCALL, uint32_t, Pixel555_MixTwoAlphas, (MixTwoAlphas_MixLevels *self, uint16_t *out, const uint16_t *in)) {
    uint32_t src_level = Pixel_MulTable[(((const uint8_t *)in)[2] + (self->src_level << 4)) << 4];
    uint32_t dst_level = Pixel_MulTable[0xf0 + (self->dst_level << 8)];

    uint32_t src_index = ((src_level & 0xf0) << 12) + *in;
    uint32_t dst_index = ((dst_level & 0xf0) << 12) + *out;

    uint16_t src_part = *(const uint16_t *)(ADDR(Pixel_Scale555) + src_index * 2);
    uint16_t dst_part = *(const uint16_t *)(ADDR(Pixel_Scale555) + dst_index * 2);
    *out = (uint16_t)(src_part + dst_part);
    return (uint32_t)(uintptr_t)out;
}

typedef struct MixState MixState;

struct MixState {
    uint32_t src_level; /* 0x00 */
    uint32_t dst_level; /* 0x04 */
};
_Static_assert(offsetof(MixState, src_level) == 0 && offsetof(MixState, dst_level) == 4, "MixState");

/* mixes the first three bytes of in into out through two level bytes taken from self and in[3] */
GAME_FN(0x4ed3b0, THISCALL, void, Pixel24_MixTwoAlphas, (MixState *self, uint8_t *out, const uint8_t *in)) {
    uint32_t src_level = (uint32_t)Pixel_MulTable[(in[3] << 8) + self->src_level] << 8;
    uint32_t dst_level = (uint32_t)Pixel_AlphaTable[self->dst_level] << 8;

    uint8_t out0 = out[0];
    uint8_t out1 = out[1];
    uint8_t out2 = out[2];
    uint8_t in0 = in[0];
    uint8_t in1 = in[1];
    uint8_t in2 = in[2];

    uint8_t r0 = Pixel_MulTable[out0 + dst_level] + Pixel_MulTable[in0 + src_level];
    uint8_t r1 = Pixel_MulTable[in1 + src_level] + Pixel_MulTable[out1 + dst_level];
    uint8_t r2 = Pixel_MulTable[in2 + src_level] + Pixel_MulTable[out2 + dst_level];

    out[1] = r1;
    out[2] = r2;
    out[0] = r0;
}

/* a 24-bit source pixel, split into the color word and its third byte */
typedef struct {
    uint16_t color; /* 0x00 */
    uint8_t byte;   /* 0x02 */
} SrcPixel24;
_Static_assert(offsetof(SrcPixel24, color) == 0 && offsetof(SrcPixel24, byte) == 2, "SrcPixel24");

/* the "this" of the keyed 565 routine: the key color and two blend levels */
typedef struct {
    uint16_t key;    /* 0x00 */
    uint16_t pad;    /* 0x02 */
    uint32_t level;  /* 0x04 */
    uint32_t level2; /* 0x08 */
} KeyedBlendCtx;
_Static_assert(offsetof(KeyedBlendCtx, level) == 4 && offsetof(KeyedBlendCtx, level2) == 8, "KeyedBlendCtx");

/* the precomputed blend results, indexed by the multiply result's high nibble and the color */
#define BLEND_TABLE ((const uint16_t *)ADDR(Pixel_Scale565))

/* remaps the source pixel through two blend tables and adds it into the destination color */
GAME_FN(0x4ed450, THISCALL, void, Keyed565_MixTwoAlphas, (KeyedBlendCtx *self, uint16_t *out, SrcPixel24 *src)) {
    if (src->color == self->key) return;

    uint32_t mul = Pixel_MulTable[((self->level << 4) + src->byte) << 4];
    uint16_t srcPart = BLEND_TABLE[((mul & 0xf0) << 12) + src->color];

    uint32_t mulOut = Pixel_MulTable[0xf0 + (self->level2 << 8)];
    *out = srcPart + BLEND_TABLE[((mulOut & 0xf0) << 12) + *out];
}

/* the precomputed blend results, indexed by the multiply result's high nibble and the color */
#define MixTwoAlphas_BLEND_TABLE ((const uint16_t *)ADDR(Pixel_Scale555))

/* remaps the source pixel through two blend tables and writes the sum of both to the destination */
GAME_FN(0x4ed4c0, THISCALL, void, Keyed555_MixTwoAlphas, (KeyedBlendCtx *self, uint16_t *out, SrcPixel24 *src)) {
    if (src->color == self->key) return;

    uint32_t mul = Pixel_MulTable[((self->level << 4) + src->byte) << 4];
    uint16_t srcPart = MixTwoAlphas_BLEND_TABLE[((mul & 0xf0) << 12) + src->color];

    uint32_t mulOut = Pixel_MulTable[0xf0 + (self->level2 << 8)];
    *out = srcPart + MixTwoAlphas_BLEND_TABLE[((mulOut & 0xf0) << 12) + *out];
}

/* blends src into dst through the multiply and alpha tables unless src matches the key color; returns dst */
GAME_FN(0x4ed530, THISCALL, uint32_t, Keyed24_MixTwoAlphas, (KeyedLevels *self, uint8_t *dst, uint32_t *src)) {
    uint32_t diff = *src ^ self->key;
    if ((diff & 0xffffffu) == 0) return diff;

    const uint8_t *srcBytes = (const uint8_t *)src;
    uint32_t mulKey = (uint32_t)Pixel_MulTable[srcBytes[3] * 0x100u + self->level] * 0x100u;
    uint32_t alphaKey = (uint32_t)Pixel_AlphaTable[self->level2] * 0x100u;

    uint8_t mixed1 = Pixel_MulTable[srcBytes[1] + mulKey] + Pixel_MulTable[dst[1] + alphaKey];
    uint8_t mixed0 = Pixel_MulTable[dst[0] + alphaKey] + Pixel_MulTable[srcBytes[0] + mulKey];
    uint8_t mixed2 = Pixel_MulTable[srcBytes[2] + mulKey] + Pixel_MulTable[dst[2] + alphaKey];

    dst[1] = mixed1;
    dst[2] = mixed2;
    dst[0] = mixed0;
    return (uint32_t)dst;
}

/* looks up a byte in a table indexed by (*src << 3) & 0xff, and stores its high nibble at dst[2] */
GAME_FN(0x4ed5e0, THISCALL, void, Pixel16A_SetPatternAlpha, (uint8_t *table, uint8_t *dst, uint8_t *src)) {
    dst[2] = table[(*src << 3) & 0xff] >> 4;
}

/* mixes a pixel against a pattern through a byte level table and two word lookup tables */
GAME_FN(0x4ed600, THISCALL, void, Pixel565_MixPattern, (void *self, uint16_t *out, uint16_t *in, uint32_t p3, uint32_t p4)) {
    const uint8_t *levelTable = *(const uint8_t **)self;
    uint8_t product = levelTable[((p4 & 0xf) << 4) + (p3 & 0xf)];
    uint32_t t = (Pixel_MulTable[(((uint32_t)product << 4) + ((const uint8_t *)in)[2]) << 4] & 0xf0) << 12;
    uint32_t outIndex = (t ^ 0xf0000u) + *out;
    uint32_t inIndex = *in + t;
    uint16_t fromOut = *(const uint16_t *)(uintptr_t)(ADDR(Pixel_Scale565) + outIndex * 2);
    uint16_t fromIn = *(const uint16_t *)(uintptr_t)(ADDR(Pixel_Scale565) + inIndex * 2);
    *out = (uint16_t)(fromOut + fromIn);
}

/* table-indexed transform that combines two 16-bit table entries into *pOut */
GAME_FN(0x4ed670, THISCALL, void, Pixel555_MixPattern,
        (uint32_t *self, uint16_t *pOut, uint16_t *pIn, uint32_t a3, uint32_t a4))
{
    uint32_t base = *self;
    uint32_t idx = ((a4 & 0xf) << 4) + (a3 & 0xf);
    uint32_t b0 = ((uint8_t *)(uintptr_t)base)[idx];
    uint32_t b1 = *((uint8_t *)pIn + 2);
    uint32_t t = (b0 << 4) + b1;
    uint8_t tableByte = (&GAME_VAR(uint8_t, ADDR(Pixel_MulTable)))[t << 4];
    uint32_t sel = (uint32_t)(tableByte & 0xf0) << 12;

    uint32_t idx1 = (sel ^ 0xf0000) + *pOut;
    uint16_t v1 = (&GAME_VAR(uint16_t, ADDR(Pixel_Scale555)))[idx1];
    uint32_t idx2 = sel + *pIn;
    uint16_t v2 = (&GAME_VAR(uint16_t, ADDR(Pixel_Scale555)))[idx2];

    *pOut = (uint16_t)(v1 + v2);
}

GAME_EMPTY_INIT(0x4ed6e0, Palette_StaticInit)

/* applies a per-palette delta lookup to three color bytes in place */
GAME_FN(0x4ed710, THISCALL, void, Pixel24_MixOwnAlpha, (uint8_t *dst_param, const uint8_t *src_param, int32_t index)) {
    volatile uint8_t *dst = dst_param;
    const volatile uint8_t *src = src_param;
    uint32_t table;
    uint32_t off;
    uint8_t cur2, cur1, cur0;
    uint8_t delta;

    table = *(const volatile uint8_t *)(uint32_t)(ADDR(Pixel_MulTable) + (uint32_t)index + ((uint32_t)src[3] << 8));
    off = table << 9;

    cur2 = dst[2];
    delta = *(const volatile uint8_t *)(uint32_t)(ADDR(Pixel_DiffTable) + off + ((uint32_t)src[2] - (uint32_t)cur2));
    cur1 = dst[1];
    dst[2] = (uint8_t)(cur2 + delta);

    delta = *(const volatile uint8_t *)(uint32_t)(ADDR(Pixel_DiffTable) + off + ((uint32_t)src[1] - (uint32_t)cur1));
    cur0 = dst[0];
    dst[1] = (uint8_t)(cur1 + delta);

    delta = *(const volatile uint8_t *)(uint32_t)(ADDR(Pixel_DiffTable) + off + ((uint32_t)src[0] - (uint32_t)cur0));
    dst[0] = (uint8_t)(cur0 + delta);
}

/* blends three color bytes using a delta table chosen by src[3] and a selector */
GAME_FN(0x4ed790, THISCALL, uint8_t *, Pixel24_MixOwnAlphaBgr, (uint8_t *dst, const uint8_t *src, uint32_t sel)) {
    uint32_t idx = *(uint8_t *)(ADDR(Pixel_MulTable) + (((uint32_t)src[3] << 8) + sel));
    uint32_t base = idx << 9;

    uint8_t d0 = dst[0];
    uint8_t s0 = src[0];
    uint8_t r0 = *(uint8_t *)(ADDR(Pixel_DiffTable) + base + ((uint32_t)s0 - (uint32_t)d0));
    uint8_t v0 = (uint8_t)(d0 + r0);
    uint8_t d1 = dst[1];
    dst[0] = v0;

    uint8_t s1 = src[1];
    uint8_t r1 = *(uint8_t *)(ADDR(Pixel_DiffTable) + base + ((uint32_t)s1 - (uint32_t)d1));
    uint8_t v1 = (uint8_t)(d1 + r1);
    uint8_t d2 = dst[2];
    dst[1] = v1;

    uint8_t s2 = src[2];
    uint8_t r2 = *(uint8_t *)(ADDR(Pixel_DiffTable) + base + ((uint32_t)s2 - (uint32_t)d2));
    dst[2] = (uint8_t)(d2 + r2);

    return dst;
}

/* blends a pixel toward the other one's alpha, byte by byte, through the multiplier and delta tables */
GAME_FN(0x4ed810, THISCALL, uint32_t, Pixel32_MixOwnAlpha, (uint8_t *self, uint8_t *other, uint32_t index)) {
    uint32_t offset = Pixel_MulTable[((uint32_t)other[3] << 8) + index] << 9;

    uint8_t blue = self[2];
    uint8_t blueDelta = Pixel_DiffTable[offset + (uint32_t)other[2] - blue];
    uint8_t green = self[1];
    self[2] = blue + blueDelta;

    uint8_t greenDelta = Pixel_DiffTable[offset + (uint32_t)other[1] - green];
    uint8_t red = self[0];
    self[1] = green + greenDelta;

    uint8_t redDelta = Pixel_DiffTable[offset + (uint32_t)other[0] - red];
    self[3] = 0;
    self[0] = red + redDelta;

    return (uint32_t)(uintptr_t)self;
}

/* blends the pixel at self towards the source by the source's own alpha, and clears the alpha byte */
GAME_FN(0x4ed8a0, THISCALL, uint32_t, Pixel32_MixOwnAlphaBgr, (uint8_t *self, const uint8_t *src, uint32_t alpha)) {
    uint32_t level = ALPHA_OF(src[3]);
    uint32_t blk = level << 9;

    uint8_t t0 = self[0];
    uint8_t r0 = t0 + TAB8(DIFF_TABLE, blk + src[0] - t0);
    uint8_t t1 = self[1];
    self[0] = r0;
    uint8_t r1 = t1 + TAB8(DIFF_TABLE, blk + src[1] - t1);
    uint8_t t2 = self[2];
    self[1] = r1;
    uint8_t r2 = t2 + TAB8(DIFF_TABLE, blk + src[2] - t2);
    self[3] = 0;
    self[2] = r2;

    return (uint32_t)(uintptr_t)self;
}

/* Blends the RGB565 pixel at dst towards the source, per channel, through the two color lookup tables */
GAME_FN(0x4ed930, THISCALL, uint32_t, Pixel565_MixPerChannel, (uint16_t *dst, const uint8_t *src, uint32_t alpha)) {
    uint16_t dest = *dst;
    uint32_t source = src[0] | src[1] << 8;
    uint32_t level = TAB8(MUL_TABLE, alpha + (src[2] << 12));
    uint32_t r = (TAB8(INV_TABLE, level + ((dest >> 8) & 0xf8)) + TAB8(MUL_TABLE, level + (src[1] & 0xf8))) & 0xf8;
    uint32_t g = (TAB8(INV_TABLE, level + ((dest >> 3) & 0xfc)) + TAB8(MUL_TABLE, level + ((source >> 3) & 0xfc))) & 0xfc;
    uint32_t b = (TAB8(MUL_TABLE, level + ((src[0] << 3) & 0xff)) + TAB8(INV_TABLE, level + (((dest & 0xff) << 3) & 0xff))) & 0xff;

    *dst = (uint16_t)((r << 8) | (g << 3) | (b >> 3));
    return (uint32_t)(uintptr_t)dst;
}

/* blends the RGB555 pixel at self towards the other by the other's own 4-bit alpha, per channel */
GAME_FN(0x4eda00, THISCALL, uint16_t *, Pixel555_MixPerChannel, (uint16_t *self, uint16_t *other, uint32_t alpha)) {
    uint32_t level = ALPHA_OF(((const uint8_t *)other)[2] << 4);
    *self = mix555(*other, *self, level);
    return self;
}

/* blends the pixel at self towards the source by the source's own alpha, and sets the alpha byte to 0xff.
 * The channels are done from the top byte down, reading each one just before it is written back */
GAME_FN(0x4edad0, THISCALL, void, Pixel32_MixOwnAlphaOpaque, (uint8_t *self, const uint8_t *src, uint32_t alpha)) {
    uint32_t level = ALPHA_OF(src[3]);

    uint8_t self2 = self[2];
    uint8_t new2 = self2 + TAB8(DIFF_TABLE, (level << 9) + src[2] - self2);
    uint8_t self1 = self[1];
    self[2] = new2;
    uint8_t new1 = self1 + TAB8(DIFF_TABLE, (level << 9) + src[1] - self1);
    uint8_t self0 = self[0];
    self[1] = new1;
    uint8_t new0 = self0 + TAB8(DIFF_TABLE, (level << 9) + src[0] - self0);

    self[3] = 0xff;
    self[0] = new0;
}

/* nudges three color components toward a source triple via two lookup tables, then forces the alpha byte to 0xff */
GAME_FN(0x4edb60, THISCALL, uint32_t, Pixel32_MixOwnAlphaOpaqueBgr, (uint8_t *dst, uint8_t *src, int32_t level)) {
    uint32_t base = ADDR(Pixel_DiffTable) + ((uint32_t)Pixel_MulTable[(uint32_t)level + ((uint32_t)src[3] << 8)] << 9);

    uint8_t old = dst[0];
    uint8_t mixed = *(const uint8_t *)(uintptr_t)(base + (uint32_t)src[0] - (uint32_t)old);
    dst[0] = mixed + old;

    old = dst[1];
    mixed = *(const uint8_t *)(uintptr_t)(base + (uint32_t)src[1] - (uint32_t)old);
    dst[1] = mixed + old;

    old = dst[2];
    mixed = *(const uint8_t *)(uintptr_t)(base + (uint32_t)src[2] - (uint32_t)old);
    dst[3] = 0xff;
    dst[2] = mixed + old;

    return (uint32_t)(uintptr_t)dst;
}

/* blends each channel of self toward src through the mul and alpha tables and stores it back */
GAME_FN(0x4edbf0, THISCALL, uint8_t *, Pixel24_MixOwnTwoLevels, (uint8_t *self, uint8_t *src, uint32_t level, uint32_t alpha)) {
    const uint8_t *mulTable = (const uint8_t *)ADDR(Pixel_MulTable);
    const uint8_t *alphaTable = (const uint8_t *)ADDR(Pixel_AlphaTable);
    uint32_t srcBase = (uint32_t)mulTable[(uint32_t)src[3] * 0x100u + level] << 8;
    uint32_t alphaBase = (uint32_t)alphaTable[alpha] << 8;
    uint8_t sumGreen = (uint8_t)(mulTable[srcBase + src[1]] + mulTable[alphaBase + self[1]]);
    uint8_t sumBlue = (uint8_t)(mulTable[srcBase + src[2]] + mulTable[alphaBase + self[2]]);
    uint8_t sumRed = (uint8_t)(mulTable[srcBase + src[0]] + mulTable[alphaBase + self[0]]);

    self[1] = sumGreen;
    self[0] = sumRed;
    self[2] = sumBlue;
    return self;
}

/* blends the pixel in a toward b through the mul and alpha tables, then zeroes the alpha byte */
GAME_FN(0x4edc90, THISCALL, uint8_t *, Pixel32_MixOwnTwoLevels,
        (uint8_t *a, uint8_t *b, uint32_t level, uint32_t alpha)) {
    const uint8_t *mul = (const uint8_t *)ADDR(Pixel_MulTable);
    const uint8_t *alphaTable = (const uint8_t *)ADDR(Pixel_AlphaTable);

    uint32_t mulRow = (uint32_t)mul[((uint32_t)b[3] << 8) + level] << 8;
    uint32_t alphaRow = (uint32_t)alphaTable[alpha] << 8;

    a[2] = (uint8_t)(mul[mulRow + b[2]] + mul[alphaRow + a[2]]);
    a[1] = (uint8_t)(mul[mulRow + b[1]] + mul[alphaRow + a[1]]);
    a[0] = (uint8_t)(mul[mulRow + b[0]] + mul[alphaRow + a[0]]);
    a[3] = 0;

    return a;
}

/* blends a 32-bit pixel toward the source through the multiply tables and clears the alpha byte */
GAME_FN(0x4edd20, THISCALL, void, Pixel32_MixOwnTwoLevelsBgr, (uint8_t *self, const uint8_t *src, uint32_t srcLevel, uint32_t ownLevel)) {
    const uint8_t *mul = (const uint8_t *)ADDR(Pixel_MulTable);
    const uint8_t *alphaTable = (const uint8_t *)ADDR(Pixel_AlphaTable);
    uint32_t srcRow = ((uint32_t)mul[((uint32_t)src[3] << 8) + srcLevel]) << 8;
    uint32_t ownRow = ((uint32_t)alphaTable[ownLevel]) << 8;

    self[0] = (uint8_t)(mul[srcRow + src[0]] + mul[ownRow + self[0]]);
    self[1] = (uint8_t)(mul[srcRow + src[1]] + mul[ownRow + self[1]]);
    self[2] = (uint8_t)(mul[srcRow + src[2]] + mul[ownRow + self[2]]);
    self[3] = 0;
}

/* blends two 16-bit pixels component by component through Pixel_MulTable and stores the result in self */
GAME_FN(0x4eddb0, THISCALL, uint16_t *, Pixel565_MixBothAlphas,
        (uint16_t *self, uint16_t *other, uint32_t rowOffset, uint32_t otherRowOffset)) {
    const uint8_t *tbl = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t selfByte2 = ((const uint8_t *)self)[2];
    uint32_t otherByte2 = ((const uint8_t *)other)[2];
    uint16_t selfColor = self[0];
    uint16_t otherColor = other[0];

    uint32_t otherBase = tbl[(otherByte2 << 12) + rowOffset];
    uint32_t selfBase = tbl[(selfByte2 << 12) + otherRowOffset];

    uint32_t selfTop = (selfColor >> 8) & 0xf8u;
    uint32_t otherTop = (otherColor >> 8) & 0xf8u;
    uint32_t top = (tbl[selfTop + selfBase] + tbl[otherTop + otherBase]) & 0xf8u;

    uint32_t selfMid = (selfColor >> 3) & 0xfcu;
    uint32_t otherMid = (otherColor >> 3) & 0xfcu;
    uint32_t mid = (tbl[selfMid + selfBase] + tbl[otherMid + otherBase]) & 0xfcu;

    uint32_t selfLow = ((selfColor & 0xffu) << 3) & 0xffu;
    uint32_t otherLow = ((otherColor & 0xffu) << 3) & 0xffu;
    uint32_t low = (uint8_t)(tbl[selfLow + selfBase] + tbl[otherLow + otherBase]) >> 3;

    self[0] = (uint16_t)((top << 8) | (mid << 3) | low);
    return self;
}

/* reads one byte of the multiply table that sits at Pixel_MulTable */
static uint8_t MulByte(uint32_t index)
{
    return Pixel_MulTable[index];
}

/* Blends two 555 pixels, each weighted by its own alpha byte. */
GAME_FN(0x4edeb0, FASTCALL, uint16_t *, Pixel555_MixBothAlphas,
        (uint16_t *dst, uint32_t unused_edx, uint16_t *src,
         uint32_t srcLevel, uint32_t dstLevel))
{
    uint16_t dstColor = *dst;
    uint16_t srcColor = *src;
    uint8_t dstAlpha = ((const uint8_t *)dst)[2];
    uint8_t srcAlpha = ((const uint8_t *)src)[2];

    uint8_t srcBase = MulByte(srcLevel + (srcAlpha << 12));
    uint8_t dstBase = MulByte(dstLevel + (dstAlpha << 12));

    uint8_t red = MulByte(dstBase + ((dstColor >> 7) & 0xf8)) +
                  MulByte(srcBase + ((srcColor >> 7) & 0xf8));
    red &= 0xf8;

    uint8_t green = MulByte(dstBase + ((dstColor >> 2) & 0xf8)) +
                    MulByte(srcBase + ((srcColor >> 2) & 0xf8));
    green &= 0xf8;

    uint8_t blue = MulByte(dstBase + (uint8_t)(dstColor << 3)) +
                   MulByte(srcBase + (uint8_t)(srcColor << 3));
    blue >>= 3;

    *dst = ((red << 5) | green) << 2 | blue;
    return dst;
}

/* Blends the destination pixel with the source, each side weighted through Pixel_MulTable by its own alpha, then sets alpha to 255. */
GAME_FN(0x4edfa0, THISCALL, uint32_t, Pixel32_MixBothAlphas, (uint8_t *self, const uint8_t *src, uint32_t src_level, uint32_t dst_level)) {
    uint32_t src_index = (uint32_t)Pixel_MulTable[(src[3] << 8) + src_level] << 8;
    uint32_t dst_index = (uint32_t)Pixel_MulTable[(self[3] << 8) + dst_level] << 8;

    self[2] = Pixel_MulTable[src[2] + src_index] + Pixel_MulTable[self[2] + dst_index];
    self[1] = Pixel_MulTable[src[1] + src_index] + Pixel_MulTable[self[1] + dst_index];
    self[0] = Pixel_MulTable[src[0] + src_index] + Pixel_MulTable[self[0] + dst_index];
    self[3] = 0xff;
    return (uint32_t)(uintptr_t)self;
}

/* blends the low three bytes of self with src through Pixel_MulTable, each side weighted by its own alpha, and makes self opaque */
GAME_FN(0x4ee040, THISCALL, uint32_t, Pixel32_MixBothAlphasBgr, (uint8_t *self, uint8_t *src, uint32_t srcLevel, uint32_t dstLevel)) {
    uint8_t *tbl = (uint8_t *)ADDR(Pixel_MulTable);
    uint32_t srcRow = (uint32_t)tbl[(src[3] << 8) + srcLevel] << 8;
    uint32_t dstRow = (uint32_t)tbl[(self[3] << 8) + dstLevel] << 8;

    self[0] = tbl[srcRow + src[0]] + tbl[dstRow + self[0]];
    self[1] = tbl[srcRow + src[1]] + tbl[dstRow + self[1]];
    self[2] = tbl[srcRow + src[2]] + tbl[dstRow + self[2]];
    self[3] = 0xff;
    return (uint32_t)self;
}

/* Adds signed delta bytes from a 512-entry table at 0x60ef03 to bytes 0-2 of an RGBA-like 4-byte value. */
GAME_FN(0x4ee0e0, THISCALL, uint32_t, Pixel32_MixSourceAlpha, (uint8_t *pixel, uint8_t *source)) {
    volatile uint8_t *out = pixel;
    const volatile uint8_t *in = source;

    uint32_t source_byte = in[2];
    uint32_t alpha = in[3];
    uint8_t dest_byte = out[2];
    uint32_t table_row = alpha << 9;
    uint32_t table_index = source_byte - (uint32_t)dest_byte;
    uint8_t delta = *(volatile uint8_t *)(ADDR(Pixel_DiffTable) + table_row + table_index);
    uint8_t mixed = delta + dest_byte;

    dest_byte = out[1];
    out[2] = mixed;

    source_byte = in[1];
    table_index = source_byte - (uint32_t)dest_byte;
    delta = *(volatile uint8_t *)(ADDR(Pixel_DiffTable) + table_row + table_index);
    mixed = delta + dest_byte;

    dest_byte = out[0];
    out[1] = mixed;

    source_byte = in[0];
    table_index = source_byte - (uint32_t)dest_byte;
    delta = *(volatile uint8_t *)(ADDR(Pixel_DiffTable) + table_row + table_index);
    mixed = delta + dest_byte;

    out[3] = 0;
    out[0] = mixed;

    return (uint32_t)(uintptr_t)pixel;
}

/* applies a per-channel palette delta indexed by delta[3], then clears alpha */
GAME_FN(0x4ee160, THISCALL, void, Pixel32_MixSourceAlphaBgr, (uint8_t *self, uint8_t *delta)) {
    const uint8_t *table = (const uint8_t *)DIFF_TABLE;
    uint8_t d0 = delta[0];
    uint8_t mode = delta[3];
    int32_t base = (int32_t)mode * 0x200;

    uint8_t c0 = self[0];
    uint8_t r0 = (uint8_t)(table[base + (int32_t)d0 - (int32_t)c0] + c0);
    uint8_t c1 = self[1];
    self[0] = r0;

    uint8_t d1 = delta[1];
    uint8_t r1 = (uint8_t)(table[base + (int32_t)d1 - (int32_t)c1] + c1);
    uint8_t c2 = self[2];
    self[1] = r1;

    uint8_t d2 = delta[2];
    uint8_t r2 = (uint8_t)(table[base + (int32_t)d2 - (int32_t)c2] + c2);
    self[3] = 0;
    self[2] = r2;
}
