/* Adding, subtracting and fading single pixels */
#include "../pixels.h"

/* Subtracts one packed 565 pixel from another, channel by channel, clamping each at zero */
GAME_FN(0x4eebc0, THISCALL, uint32_t, Pixel565_SubSat, (uint16_t *self, uint16_t *param))
{
    uint16_t minuend = *self;
    uint16_t subtrahend = *param;

    uint32_t half_minuend = (~(uint32_t)minuend >> 1) & 0x7bef;
    uint32_t half_subtrahend = ((uint32_t)subtrahend >> 1) & 0x7bef;
    uint16_t not_minuend = ~minuend;

    uint16_t clamp = (uint16_t)(((half_minuend ^ half_subtrahend) + (not_minuend & subtrahend)) & 0x8410);
    uint16_t shifted = clamp + 0x3df0;

    shifted = (shifted & 0x8000) ? (uint16_t)((shifted >> 5) | 0xf800) : (uint16_t)(shifted >> 5);
    uint16_t mask = (uint16_t)(((shifted & 0xfbff) + 0x200) ^ 0x3ef);

    *self = (mask | minuend) - (mask | subtrahend);
    return (uint32_t)self;
}

/* folds a 32-bit word from another object into *self using a mixed bitwise formula */
GAME_FN(0x4eec20, THISCALL, uint32_t, PixelPair565_SubSat, (uint32_t *self, uint32_t *other)) {
    uint32_t current = *self;
    uint32_t faded = *other;
    uint32_t inv = ~current;
    uint32_t v = (inv & faded) + (((inv ^ faded) >> 1) & 0x7bef7bef);
    v &= 0x84108410;
    v += 0x3df7bdf0;
    v = (uint32_t)((int32_t)v >> 5);
    v &= 0xfbff7bff;
    v += 0x02004200;
    v ^= 0x03ef7bef;
    *self = (v | current) - (v | faded);
    return (uint32_t)(uintptr_t)self;
}

/* blends a 16-bit color using a lookup table selected by a parameter's low word and nibble */
GAME_FN(0x4ef7a0, THISCALL, uint16_t *, Pixel555_AddFaded, (uint16_t *self, uint16_t *param)) {
    uint32_t index = ((((uint32_t)*(const uint8_t *)((const uint8_t *)param + 2)) & 0xf) << 16)
                   + (uint32_t)*(const uint16_t *)param;
    uint32_t lookup = (uint32_t)Pixel_Scale555[index];
    uint32_t current = (uint32_t)*self;

    uint32_t v = ((lookup ^ current) & 0x7bde) + 2 * (lookup & current);
    v = (v >> 5) & 0x421;
    v = (v + 0x3def) ^ 0x3def;

    uint32_t result = (lookup - v) + current;
    result |= v;
    *self = (uint16_t)result;
    return self;
}

/* mixes a 16-bit word using a table lookup derived from a packed 16-bit parameter */
GAME_FN(0x4ef800, THISCALL, uint32_t, Pixel565_AddFaded, (uint16_t *self, uint16_t *param)) {
    uint32_t index = (((uint32_t)((uint8_t *)param)[2] & 0xf) << 16) + (uint32_t)param[0];
    uint32_t lookup = *(const uint16_t *)(ADDR(Pixel_Scale565) + index * 2);
    uint32_t current = self[0];

    uint32_t v = ((lookup ^ current) >> 1) & 0x7bef;
    v = (v + (lookup & current)) & 0x8410;
    v = (v + 0x3df0) & 0xffff;

    uint32_t shifted = v >> 5;
    if (v & 0x8000) {
        shifted |= 0xf800;
    }
    shifted &= 0xfbff;

    uint32_t w = (shifted + 0x200) ^ 0x3ef;
    uint32_t result = (lookup - w + current) & 0xffff;
    result |= w;

    self[0] = (uint16_t)result;
    return (uint32_t)self;
}

/* combines a 15-bit color with an indexed palette color and stores the result back */
GAME_FN(0x4f22e0, THISCALL, uint32_t, Pixel555_SubFaded, (uint16_t *dst, uint8_t *src)) {
    uint16_t current = *dst;
    uint32_t index = ((uint32_t)(src[2] & 0x0f) << 16) + (uint32_t)*(uint16_t *)src;
    uint32_t lookup = Pixel_Scale555[index];

    uint32_t not_current = ~(uint32_t)current;
    uint32_t v = ((not_current ^ lookup) & 0x7bde) + ((not_current & lookup) << 1);
    uint32_t w = (v >> 5) & 0x421;
    w = (w + 0x3def) ^ 0x3def;

    *dst = (uint16_t)((w | (uint32_t)current) - (w | lookup));
    return (uint32_t)dst;
}

/* looks up a 16-bit value via the table at 0x62ee04 and blends it into *self */
GAME_FN(0x4f2340, THISCALL, uint32_t, Pixel565_SubFaded, (uint16_t *self, uint16_t *param)) {
    uint32_t current = *self;
    uint32_t index = ((uint32_t)(*((uint8_t *)param + 2) & 0xf) << 16) + (uint32_t)*param;
    uint32_t lookup = Pixel_Scale565[index];

    uint32_t not_current = ~current;
    uint32_t v = ((not_current >> 1) & 0x7bef) ^ ((lookup >> 1) & 0x7bef);
    v = (v + (not_current & lookup)) & 0x8410;
    v = (v + 0x3df0) & 0xffff;
    v = (v >> 5) | ((v & 0x8000) ? 0xf800 : 0);
    v = ((v & 0xfbff) + 0x200) ^ 0x3ef;

    uint32_t result = ((v | current) - (v | lookup)) & 0xffff;
    *self = (uint16_t)result;
    return (uint32_t)self;
}

/* Looks up a word in a table indexed by the parameter's high nibble and the current word, then stores it back */
GAME_FN(0x4f6930, THISCALL, uint16_t *, Pixel555_Fade, (uint16_t *self, uint32_t level)) {
    uint16_t *scale = &GAME_VAR(uint16_t, ADDR(Pixel_Scale555));
    uint32_t index = ((level & 0xf0u) << 12) + (uint32_t)*self;
    *self = scale[index];
    return self;
}

/* remaps the first three bytes of this object through a 256-entry table selected by the argument */
GAME_FN(0x4f7fa0, THISCALL, uint32_t, Pixel24_Fade, (uint8_t *self, int32_t tableIndex)) {
    const uint8_t *tbl = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t base = (uint32_t)tableIndex << 8;
    uint8_t map0 = tbl[base + self[0]];
    uint8_t map1 = tbl[base + self[1]];
    uint8_t map2 = tbl[base + self[2]];

    self[1] = map1;
    self[2] = map2;
    self[0] = map0;
    return (uint32_t)(uintptr_t)self;
}

/* maps each color byte through the 256-entry table for the given fade level, reading all three first */
GAME_FN(0x4f8650, THISCALL, void, Pixel24_FadeBgr, (uint8_t *self, uint32_t tableIndex)) {
    const uint8_t *table = Pixel_MulTable + (tableIndex << 8);
    uint8_t new2 = table[self[2]];
    uint8_t new1 = table[self[1]];
    uint8_t new0 = table[self[0]];

    self[1] = new1;
    self[0] = new0;
    self[2] = new2;
}

/* blends two packed 24-bit color values and writes the 24-bit result into this */
GAME_FN(0x4f86a0, THISCALL, uint32_t, Pixel24_AddSat, (uint32_t *self, const uint32_t *other)) {
    uint32_t a = self[0] & 0xffffff;
    uint32_t b = other[0] & 0xffffff;
    uint32_t t = ((((b ^ a) & 0xfefefe) + (b & a) * 2) >> 8) & 0x10101;
    t = (t + 0x7f7f7f) ^ 0x7f7f7f;
    uint32_t r = (b - t + a) | t;

    *(uint16_t *)self = (uint16_t)r;
    ((uint8_t *)self)[2] = (uint8_t)(r >> 16);
    return (uint32_t)self;
}

/* maps each color byte through the 256-entry table for the given fade level, alpha becomes 0 */
GAME_FN(0x4f92c0, THISCALL, void, Pixel32_Fade, (uint8_t *self, int32_t tableIndex)) {
    const uint8_t *table = Pixel_MulTable + ((uint32_t)tableIndex << 8);
    self[0] = table[self[0]];
    self[1] = table[self[1]];
    self[2] = table[self[2]];
    self[3] = 0;
}

/* blends two 16-bit color words using SNES-style math and stores the result in this */
GAME_FN(0x4fdd40, THISCALL, uint16_t *, Pixel555_AddSat, (uint16_t *self, uint16_t *other)) {
    uint32_t a = *self;
    uint32_t b = *other;
    uint32_t t = (((b ^ a) & 0x7bde) + (b & a) * 2) >> 5 & 0x421;
    t = (t + 0x3def) ^ 0x3def;
    *self = (uint16_t)((b - t + a) | t);
    return self;
}

/* maps each color byte through the 256-entry fade table chosen by the index, alpha becomes opaque */
GAME_FN(0x5003c0, THISCALL, void, Pixel32_FadeOpaque, (uint8_t *self, uint32_t tableIndex)) {
    uint32_t base = tableIndex << 8;
    uint8_t red = *(uint8_t *)(ADDR(Pixel_MulTable) + base + self[0]);
    uint8_t green = *(uint8_t *)(ADDR(Pixel_MulTable) + base + self[1]);
    uint8_t blue = *(uint8_t *)(ADDR(Pixel_MulTable) + base + self[2]);
    self[0] = red;
    self[1] = green;
    self[3] = 0xff;
    self[2] = blue;
}

/* fades src through a table row, then blends it in place with the existing 24-bit color */
GAME_FN(0x500400, THISCALL, uint8_t *, Pixel24_AddFaded, (uint8_t *self, const uint8_t *src)) {
    const uint8_t *table = Pixel_MulTable;
    uint32_t current = *(const uint32_t *)self & 0xffffff;
    uint32_t row = (uint32_t)src[3] << 8;
    uint32_t tint = table[row + src[0]] | (table[row + src[1]] << 8) | (table[row + src[2]] << 16);
    uint32_t t = ((((tint ^ current) & 0xfefefe) + (tint & current) * 2) >> 8) & 0x10101;
    t = (t + 0x7f7f7f) ^ 0x7f7f7f;
    uint32_t result = ((tint - t) + current) | t;

    *(uint16_t *)self = (uint16_t)result;
    self[2] = (uint8_t)(result >> 16);
    return self;
}

/* Maps each color byte through a 256-byte slice of Pixel_MulTable and sets alpha to 255. */
typedef struct ByteQuad ByteQuad;

struct ByteQuad {
    uint8_t b[4];
};
_Static_assert(offsetof(ByteQuad, b) == 0, "ByteQuad");

GAME_FN(0x500af0, THISCALL, void, Pixel32_FadeOpaqueBgr, (ByteQuad *self, uint32_t tableIndex)) {
    uint32_t base = tableIndex << 8;
    uint8_t channel;
    uint8_t mappedFirst;

    channel = self->b[2];
    self->b[2] = Pixel_MulTable[base + (uint32_t)channel];

    channel = self->b[1];
    self->b[1] = Pixel_MulTable[base + (uint32_t)channel];

    channel = self->b[0];
    mappedFirst = Pixel_MulTable[base + (uint32_t)channel];

    self->b[3] = 0xff;
    self->b[0] = mappedFirst;
}

/* Adds *src to *self byte by byte, with src's channels first faded through the mul table by its alpha byte */
GAME_FN(0x500b30, THISCALL, uint32_t, Pixel32_AddFaded, (uint32_t *self, uint32_t *src))
{
    uint32_t faded = *src;
    uint32_t base = (faded >> 24) << 8;
    uint32_t added = TAB8(MUL_TABLE, base + (faded & 0xff))
        | TAB8(MUL_TABLE, base + (faded >> 8 & 0xff)) << 8
        | TAB8(MUL_TABLE, base + (faded >> 16 & 0xff)) << 16;

    uint32_t held = *self;
    /* per-byte saturating add of held and added, done with the carry trick */
    uint32_t carry = ((held ^ added) & 0xfefefe) + ((held & added) << 1);
    carry = (carry >> 8) & 0x010101;
    carry = (carry + 0x7f7f7f) ^ 0x7f7f7f;

    *self = (held - carry) + added | carry;
    return (uint32_t)self;
}

/* Same fading add as Pixel32_AddFaded, for surfaces whose channels are the other way round */
GAME_FN(0x501190, THISCALL, uint32_t, Pixel32_AddFadedBgr, (uint32_t *self, uint32_t *src)) {
    uint32_t faded = *src;
    uint32_t base = ((const uint8_t *)src)[3] << 8;
    uint32_t added = TAB8(MUL_TABLE, base + (faded & 0xff))
        | TAB8(MUL_TABLE, base + (faded >> 8 & 0xff)) << 8
        | TAB8(MUL_TABLE, base + (faded >> 16 & 0xff)) << 16;

    uint32_t held = *self;
    /* per-byte saturating add of held and added, done with the carry trick */
    uint32_t carry = ((held ^ added) & 0xfefefe) + ((held & added) << 1);
    carry = (carry >> 8) & 0x010101;
    carry = (carry + 0x7f7f7f) ^ 0x7f7f7f;

    *self = (held - carry) + added | carry;
    return (uint32_t)self;
}

/* Per-byte saturating add of two packed pairs of RGB555 pixels, written back into *self */
GAME_FN(0x501ca0, THISCALL, uint32_t, PixelPair555_AddSat, (uint32_t *self, uint32_t *other)) {
    uint32_t pair = *other;
    uint32_t held = *self;

    uint32_t carry = (((pair ^ held) & 0x7bde7bde) + (pair & held) * 2) >> 5 & 0x04210421;
    carry = (carry + 0x3def3def) ^ 0x3def3def;

    *self = (pair - carry) + held | carry;
    return (uint32_t)self;
}

/* Fades each channel of an RGB565 pixel through the mul table, selected by the low byte of level */
GAME_FN(0x503cc0, THISCALL, uint32_t, Pixel565_FadeChannels, (uint16_t *self, uint32_t level)) {
    uint32_t base = (uint8_t)level << 8;
    uint16_t pixel = *self;

    uint32_t r = TAB8(MUL_TABLE, base + (pixel >> 8 & 0xf8)) & 0xf8;
    uint32_t g = TAB8(MUL_TABLE, base + (pixel >> 3 & 0xfc)) & 0xfc;
    uint32_t b = TAB8(MUL_TABLE, base + ((pixel & 0xff) << 3 & 0xff)) >> 3;

    *self = (uint16_t)(((r << 5) | g) << 3 | b);
    return (uint32_t)(uintptr_t)self;
}

/* Fades each channel of an RGB555 pixel through the mul table, selected by the low byte of level */
GAME_FN(0x504340, THISCALL, void, Pixel555_FadeChannels, (uint16_t *self, uint32_t level)) {
    uint32_t base = (level & 0xff) << 8;
    uint16_t pixel = *self;

    uint32_t r = TAB8(MUL_TABLE, base + ((pixel & 0x7c00) >> 7)) & 0xf8;
    uint32_t g = TAB8(MUL_TABLE, base + ((pixel & 0x03e0) >> 2)) & 0xf8;
    uint32_t b = TAB8(MUL_TABLE, base + ((pixel & 0x00ff) << 3 & 0xff)) >> 3;

    *self = (uint16_t)(((r << 5) | g) << 2 | b);
}

/* Per-byte saturating subtract of *other from *self; only the low 3 bytes are written */
GAME_FN(0x505630, THISCALL, uint32_t, Pixel24_SubSat, (uint8_t *self, const uint32_t *other)) {
    uint32_t held = FIELD(uint32_t, self, 0) & 0xffffff;
    uint32_t taken = *other & 0xffffff;

    /* borrow trick: t gathers the per-byte borrows, mask becomes 0xff where a byte had to clamp */
    uint32_t t = ((~held ^ taken) & 0xfefefe) + (~held & taken) * 2;
    uint32_t mask = (t >> 8) & 0x010101;
    mask = (mask + 0x7f7f7f) ^ 0x7f7f7f;

    uint32_t result = (held | mask) - (taken | mask);

    FIELD(uint16_t, self, 0) = (uint16_t)result;
    self[2] = (uint8_t)(result >> 16);
    return (uint32_t)self;
}

/* Per-byte saturating subtract of *other (BGR) from *self (RGB), so the source channels come in swapped */
GAME_FN(0x506890, THISCALL, uint8_t *, Pixel32_SubSatSwapped, (uint8_t *self, uint8_t *other)) {
    uint32_t r = (uint16_t)((uint32_t)self[0] - (uint32_t)other[2]);
    uint32_t g = (uint16_t)((uint32_t)self[1] - (uint32_t)other[1]);
    uint32_t b = (uint16_t)((uint32_t)self[2] - (uint32_t)other[0]);

    /* a negative byte wraps to 0xff.. and clamps to 0 */
    if (r > 0xff) r = 0;
    if (g > 0xff) g = 0;
    if (b > 0xff) b = 0;

    self[0] = (uint8_t)r;
    self[1] = (uint8_t)g;
    self[2] = (uint8_t)b;
    self[3] = 0;
    return self;
}

/* Subtracts the other 555 pixel from *self channel by channel, clamping each at zero */
GAME_FN(0x50b3e0, THISCALL, uint32_t, Pixel555_SubSat, (uint16_t *self, uint16_t *arg)) {
    uint32_t src = *self;
    uint32_t dst = *arg;
    uint32_t not_src = ~src;

    uint32_t v = (((not_src ^ dst) & 0x7bde) + (not_src & dst) * 2) >> 5 & 0x421;
    v = (v + 0x3def) ^ 0x3def;

    *self = (uint16_t)((v | src) - (v | dst));
    return (uint32_t)(uintptr_t)self;
}

/* Scales the three source bytes by the fade level in the fourth, then subtracts from *self with clamp */
GAME_FN(0x50d9e0, THISCALL, uint32_t *, Pixel24_SubFaded, (uint32_t *self, const uint8_t *in)) {
    uint32_t base = (uint32_t)in[3] << 8;
    uint32_t mapped = TAB8(MUL_TABLE, base + in[0]);
    mapped |= TAB8(MUL_TABLE, base + in[1]) << 8;
    mapped |= TAB8(MUL_TABLE, base + in[2]) << 16;

    uint32_t old = *self & 0xffffff;
    uint32_t not_old = ~old;
    uint32_t v = ((not_old ^ mapped) & 0xfefefe) + (not_old & mapped) * 2;
    v = (v >> 8 & 0x10101) + 0x7f7f7f;
    v ^= 0x7f7f7f;

    uint32_t result = (v | old) - (v | mapped);
    uint8_t *bytes = (uint8_t *)self;
    *(uint16_t *)bytes = (uint16_t)result;
    bytes[2] = (uint8_t)(result >> 16);
    return self;
}

/* Multiplies the source pixel's red, green and blue by its alpha through the byte table, then subtracts it from *self with clamping */
GAME_FN(0x50e0d0, THISCALL, uint32_t, Pixel32_SubFaded, (uint32_t *self, const uint32_t *src)) {
    uint32_t packed = *src;
    uint32_t green = (packed >> 8) & 0xff;
    uint32_t blue = packed & 0xff;
    uint32_t high = packed >> 16;
    uint32_t red = high & 0xff;
    uint32_t alpha_row = high & 0xff00;

    uint32_t scaled_red = TAB8(MUL_TABLE, alpha_row + red);
    uint32_t scaled_green = TAB8(MUL_TABLE, alpha_row + green);
    uint32_t scaled_blue = TAB8(MUL_TABLE, alpha_row + blue);
    uint32_t scaled = scaled_red << 16 | scaled_blue | scaled_green << 8;

    uint32_t old = *self;
    uint32_t not_old = ~old;
    uint32_t v = ((not_old ^ scaled) & 0xfefefe) + (not_old & scaled) * 2;
    v = (v >> 8 & 0x10101) + 0x7f7f7f;
    v ^= 0x7f7f7f;

    *self = (v | old) - (v | scaled);
    return (uint32_t)self;
}

/* Scales the low three bytes of the source by its fourth byte, then subtracts from the three bytes of *self */
GAME_FN(0x50e720, THISCALL, uint32_t, Pixel32_SubFadedBgr, (uint8_t *self, uint32_t *encoded)) {
    uint32_t packed = *encoded;
    uint32_t base = (packed >> 24) << 8;
    uint32_t sub2 = TAB8(MUL_TABLE, base + (packed >> 16 & 0xff));
    uint32_t sub1 = TAB8(MUL_TABLE, base + (packed >> 8 & 0xff));
    uint32_t sub0 = TAB8(MUL_TABLE, base + (packed & 0xff));

    uint32_t out0 = (uint32_t)self[0] - sub2;
    if ((uint16_t)out0 > 0xff) out0 = 0;
    uint32_t out1 = (uint32_t)self[1] - sub1;
    if ((uint16_t)out1 > 0xff) out1 = 0;
    uint32_t out2 = (uint32_t)self[2] - sub0;
    if ((uint16_t)out2 > 0xff) out2 = 0;

    self[0] = (uint8_t)out0;
    self[1] = (uint8_t)out1;
    self[2] = (uint8_t)out2;
    self[3] = 0;
    return (uint32_t)self;
}

/* Subtracts the other pair of 555 pixels from *self channel by channel, clamping each at zero */
GAME_FN(0x50f250, THISCALL, void, PixelPair555_SubSat, (uint32_t *self, uint32_t *other)) {
    uint32_t src = *self;
    uint32_t dst = *other;
    uint32_t not_src = ~src;

    uint32_t v = (((not_src ^ dst) & 0x7bde7bde) + (not_src & dst) * 2) >> 5 & 0x04210421;
    v = (v + 0x3def3def) ^ 0x3def3def;

    *self = (v | src) - (v | dst);
}

/* Subtracts the other pixel from *self channel by channel, clamping each at zero */
GAME_FN(0x510bf0, THISCALL, void, Pixel32_SubSat, (uint32_t *self, uint32_t *other)) {
    uint32_t src = *self;
    uint32_t dst = *other;
    uint32_t not_src = ~src;

    uint32_t v = (((not_src ^ dst) & 0xfefefe) + (not_src & dst) * 2) >> 8 & 0x10101;
    v = (v + 0x7f7f7f) ^ 0x7f7f7f;

    *self = (v | src) - (v | dst);
}
