/* Pixel adds with a color key or tint level */
#include "../types/pixel.h"
#include "../pixels.h"

/* adds the table-faded source pixel to dst, skipped when src equals this's key colour */
GAME_FN(0x51d920, THISCALL, void, Keyed565_AddFaded, (uint16_t *self, uint16_t *dst, uint16_t *src)) {
    if (*src == *self)
        return;

    uint32_t dst_pixel = *dst;
    uint32_t alpha = (uint32_t)((uint8_t *)src)[2] & 0xf;
    uint32_t idx = (alpha << 16) + *src;
    uint32_t faded = GAME_VAR(uint16_t, ADDR(Pixel_Scale565) + idx * 2);

    uint32_t carry = ((((faded ^ dst_pixel) >> 1) & 0x7bef) + (faded & dst_pixel)) & 0x8410;
    uint16_t ax = (uint16_t)(carry + 0x3df0);
    uint32_t v = ((int16_t)ax >> 5) & 0xfbff;
    v = ((v + 0x200) ^ 0x3ef) & 0xffff;
    *dst = (uint16_t)(((faded - v + dst_pixel) | v) & 0xffff);
}

/* adds the table-faded 555 source pixel to dst, skipped when src equals this's key colour */
GAME_FN(0x51d990, THISCALL, void, Keyed555_AddFaded, (uint16_t *self, uint16_t *dst, const uint16_t *src)) {
    if (*src == *self)
        return;

    uint32_t alpha = (uint32_t)((const uint8_t *)src)[2] & 0xf;
    uint32_t idx = (alpha << 16) + *src;
    uint32_t dst_pixel = *dst;
    uint32_t faded = GAME_VAR(uint16_t, ADDR(Pixel_Scale555) + idx * 2);

    uint32_t diff = (faded ^ dst_pixel) & 0x7bde;
    uint32_t common = faded & dst_pixel;
    uint32_t carry = (diff + common * 2) >> 5;
    carry &= 0x421;
    carry = (carry + 0x3def) ^ 0x3def;

    *dst = (uint16_t)((faded - carry + dst_pixel) | carry);
}

/* adds the table-faded 24-bit source pixel to dst, skipped when src equals this's colour */
GAME_FN(0x51da00, THISCALL, uint32_t, Keyed24_AddFaded, (uint32_t *self, uint32_t *dst, uint32_t *src)) {
    uint32_t src_pixel = *src;
    if (((src_pixel ^ *self) & 0xffffff) == 0)
        return (uint32_t)src;

    /* the table's row is picked by the high byte, and each channel comes back scaled on its own byte */
    uint32_t row = (src_pixel >> 24) << 8;
    uint32_t blended = Pixel_MulTable[row + (src_pixel & 0xff)]
                     | Pixel_MulTable[row + ((src_pixel >> 8) & 0xff)] << 8
                     | Pixel_MulTable[row + ((src_pixel >> 16) & 0xff)] << 16;

    uint32_t dst_pixel = *dst & 0xffffff;
    uint32_t carry = ((blended ^ dst_pixel) & 0xfefefe) + (blended & dst_pixel) * 2;
    carry = (carry >> 8) & 0x010101;
    carry = (carry + 0x7f7f7f) ^ 0x7f7f7f;

    uint32_t result = (blended - carry + dst_pixel) | carry;
    *(uint16_t *)dst = (uint16_t)result;
    result >>= 16;
    ((uint8_t *)dst)[2] = (uint8_t)result;
    return result;
}

/* tints the source pixel by this's level, fades it by its alpha nibble and adds it to dst */
GAME_FN(0x51dad0, THISCALL, uint32_t, Tinted565_Add, (uint8_t *self, uint16_t *dst, uint32_t *src)) {
    uint32_t src_pixel = *src;
    uint32_t row = (uint32_t)*self << 8;

    /* the tinted 565 colour: each channel scaled through the multiply table */
    uint32_t tinted = (uint32_t)(Pixel_MulTable[row + ((src_pixel >> 8) & 0xf8)] & 0xf8) << 5
                    | (Pixel_MulTable[row + ((src_pixel >> 3) & 0xfc)] & 0xfc);
    tinted = (tinted << 3) | (Pixel_MulTable[row + (((src_pixel & 0xff) << 3) & 0xff)] >> 3);

    uint32_t alpha = (src_pixel >> 16) & 0xf;
    uint32_t idx = (alpha << 16) | (tinted & 0xffff);
    uint32_t faded = (alpha << 16) | GAME_VAR(uint16_t, ADDR(Pixel_Scale565) + idx * 2);

    uint32_t dst_pixel = *dst;
    uint32_t carry = ((((faded ^ dst_pixel) >> 1) & 0x7bef) + (faded & dst_pixel)) & 0xffff8410;
    uint16_t ax = (uint16_t)carry;
    ax = (uint16_t)(ax + 0x3df0);
    ax = (uint16_t)((ax >> 5) | ((ax & 0x8000) ? 0xf800 : 0));
    uint32_t v = ((ax & 0xfbff) + 0x200) ^ 0x3ef;

    uint32_t out = (faded - v + dst_pixel) | v;
    *dst = (uint16_t)out;
    return v;
}

/* tints the 565 source pixel through the mul table and an indexed fade palette, then averages it into dest */
GAME_FN(0x51dba0, THISCALL, uint32_t, Tinted555_Add,
        (Tint *self, uint16_t *dest, uint32_t *src)) {
    const uint8_t *mulTable = (const uint8_t *)ADDR(Pixel_MulTable);
    const uint16_t *palette = (const uint16_t *)ADDR(Pixel_Scale555);

    uint32_t value = *src;
    uint32_t base = (uint32_t)(uint8_t)self->level << 8;

    uint32_t red = mulTable[base + ((value >> 7) & 0xf8)] & 0xf8;
    uint32_t green = mulTable[base + ((value >> 2) & 0xf8)] & 0xf8;
    uint32_t blue = mulTable[base + ((value << 3) & 0xff)] >> 3;

    uint32_t packed = ((((red << 5) | green) << 2) | blue) & 0xffff;
    uint32_t pal = palette[(((value >> 16) & 0xf) << 16) + packed];
    uint32_t pixel = *dest;

    uint32_t mask = ((pal ^ pixel) & 0x7bde) + (pal & pixel) * 2;
    mask = (mask >> 5) & 0x421;
    mask = (mask + 0x3def) ^ 0x3def;

    uint32_t out = (pal - mask + pixel) | mask;
    *dest = (uint16_t)out;
    return out;
}

/* remaps a 24-bit color through two tables selected by the tint level, then blends it into the destination */
GAME_FN(0x51dc70, THISCALL, uint32_t, Tinted24_Add, (Tint *self, uint32_t *dst, uint32_t *src)) {
    const uint8_t *mulTable = (const uint8_t *)ADDR(Pixel_MulTable);
    const uint8_t *alphaTable = (const uint8_t *)ADDR(Pixel_AlphaTable);

    uint32_t color = *src;
    uint32_t base = self->level << 8;

    uint32_t blue = color & 0xff;
    uint32_t green = (color >> 8) & 0xff;
    uint32_t red = (color >> 16) & 0xff;

    uint32_t outRed = alphaTable[mulTable[base + red]];
    uint32_t outGreen = alphaTable[mulTable[base + green]];
    uint32_t outBlue = alphaTable[mulTable[base + blue]];

    uint32_t remapped = outBlue | (outGreen << 8) | (outRed << 16);
    uint32_t old = (*dst) & 0xffffff;

    uint32_t avg = ((remapped ^ old) & 0xfefefe) + ((remapped & old) << 1);
    avg >>= 8;
    avg &= 0x010101;
    avg += 0x7f7f7f;
    avg ^= 0x7f7f7f;

    uint32_t out = ((remapped - avg) + old) | avg;

    *(uint16_t *)(void *)dst = (uint16_t)out;
    *((uint8_t *)dst + 2) = (uint8_t)(out >> 16);

    return out >> 16;
}

/* mixes the word at pOut using a table lookup unless the key word matches *this */
GAME_FN(0x51dd60, THISCALL, void, Keyed565_SubFaded, (uint32_t self, uint16_t *pOut, uint16_t *pKey))
{
    uint16_t key = pKey[0];
    if (key == *(uint16_t *)self)
        return;

    uint32_t nibble = ((const uint8_t *)pKey)[2] & 0xFu;
    uint32_t out = *pOut;
    uint32_t index = (nibble << 16) + key;
    uint32_t dst = (self & 0xFFFF0000u) | out;
    uint32_t tableWord = Pixel_Scale565[index];
    uint32_t src = (index & 0xFFFF0000u) | tableWord;

    uint32_t notDst = ~dst;
    uint32_t mix = (notDst >> 1) | (notDst & 0x80000000u);
    mix = (mix & 0x7befu) ^ ((src >> 1) & 0x7befu);
    mix += notDst & src;
    mix &= 0xffff8410u;

    uint32_t ax = (mix & 0xffffu) + 0x3df0u;
    ax &= 0xffffu;
    ax = (ax >> 5) | ((ax & 0x8000u) ? 0xf800u : 0u);
    mix = (mix & 0xffff0000u) | ax;
    mix &= 0x0000fbffu;
    mix += 0x200u;
    mix ^= 0x3efu;

    *pOut = (uint16_t)((mix | dst) - (mix | src));
}

/* subtracts a faded copy of the source pixel from the destination, unless the source matches the key colour */
GAME_FN(0x51dde0, THISCALL, void, Keyed555_SubFaded, (uint16_t *self, uint16_t *dest, uint16_t *src)) {
    const uint16_t *fadeTable = (const uint16_t *)ADDR(Pixel_Scale555);

    uint16_t key = src[0];
    if (key == *self)
        return;

    /* the byte after the colour picks one of 16 fade banks */
    uint32_t bank = (uint32_t)(FIELD(uint8_t, src, 2) & 0xf) << 16;
    uint32_t faded = fadeTable[bank + key];
    uint32_t pixel = *dest;

    uint32_t inverted = ~pixel;
    uint32_t mask = ((inverted ^ faded) & 0x7bde) + ((inverted & faded) << 1);
    mask = (mask >> 5) & 0x421;
    mask = (mask + 0x3def) ^ 0x3def;

    *dest = (uint16_t)((mask | pixel) - (mask | faded));
}

/* Maps src's 24-bit color through a palette selected by src's high byte and
   subtracts it, clamping per byte at zero, from the 24-bit color at dst.
   Does nothing when src's low 24 bits equal the this object's reference color. */
GAME_FN(0x51de50, THISCALL, uint32_t, Keyed24_SubFaded, (const uint32_t *self, uint8_t *dst, const uint8_t *src)) {
    uint32_t src_color = *(const uint32_t *)src;
    if (((src_color ^ self[0]) & 0xffffffu) == 0)
        return (uint32_t)(uintptr_t)src;

    const uint8_t *mul = Pixel_MulTable;
    uint32_t level = (uint32_t)src[3] << 8;
    uint32_t faded = (uint32_t)mul[level + src[0]]
                   | ((uint32_t)mul[level + src[1]] << 8)
                   | ((uint32_t)mul[level + src[2]] << 16);

    uint32_t dst_color = *(const uint32_t *)dst & 0xffffffu;
    uint32_t inv = ~dst_color;
    uint32_t sat = ((((inv ^ faded) & 0xfefefeu) + ((inv & faded) << 1)) >> 8) & 0x10101u;
    sat = (sat + 0x7f7f7fu) ^ 0x7f7f7fu;

    uint32_t result = (dst_color | sat) - (faded | sat);

    *(uint16_t *)dst = (uint16_t)result;
    dst[2] = (uint8_t)(result >> 16);
    return result >> 16;
}

/* maps a 32-bit color through two palette tables and blends it into a 16-bit pixel */
GAME_FN(0x51df20, THISCALL, uint32_t, Tinted565_Sub,
        (const uint8_t *self, uint16_t *dst, const uint32_t *src))
{
    uint32_t color = *src;
    const uint8_t *mul = Pixel_MulTable;
    uint32_t level = (uint32_t)self[0] << 8;

    uint32_t red   = (uint32_t)mul[level + ((color >> 8) & 0xf8u)] & 0xf8u;
    uint32_t green = (uint32_t)mul[level + ((color >> 3) & 0xfcu)] & 0xfcu;
    uint32_t blue  = (uint32_t)mul[level + (((color & 0xffu) << 3) & 0xffu)] >> 3;

    uint32_t alpha = (color >> 16) & 0xfu;
    uint32_t combo = (((red << 5) | green) << 3) | blue;
    uint32_t faded = GAME_VAR(uint16_t, ADDR(Pixel_Scale565) + ((alpha << 16) | combo) * 2u);
    uint32_t src_pix = (alpha << 16) | faded;

    uint32_t dst_pix = (uint32_t)*dst;
    uint32_t t = (((~dst_pix >> 1) & 0x7befu) ^ ((src_pix >> 1) & 0x7befu)) + (~dst_pix & src_pix);
    t &= 0xffff8410u;

    uint16_t rounded = (uint16_t)(t + 0x3df0u);
    uint16_t shifted = (rounded & 0x8000u) ? (uint16_t)((rounded >> 5) | 0xf800u) : (uint16_t)(rounded >> 5);
    uint32_t sat = ((shifted & 0xfbffu) + 0x200u) ^ 0x3efu;

    uint32_t result = (sat | dst_pix) - (sat | src_pix);
    *dst = (uint16_t)result;
    return result;
}

/* blends one palette/color-table lookup into a 16-bit accumulator using a 16-bit color blend */
GAME_FN(0x51e000, THISCALL, uint32_t, Tinted555_Sub, (uint8_t *self, uint16_t *acc, uint32_t *color)) {
    uint32_t level = (uint32_t)*self << 8;
    uint32_t src = *color;
    const uint8_t *mulTable = (const uint8_t *)ADDR(Pixel_MulTable);

    uint32_t blue = mulTable[level + ((src >> 7) & 0xf8u)] & 0xf8u;
    uint32_t green = mulTable[level + ((src >> 2) & 0xf8u)] & 0xf8u;
    uint32_t red = mulTable[level + (((src & 0xffu) << 3) & 0xffu)];

    uint32_t rgb = (((blue << 5) | green) << 2) | (red >> 3);
    uint32_t nibble = (src >> 16) & 0xfu;
    uint32_t faded = Pixel_Scale555[(nibble << 16) + (rgb & 0xffffu)];
    uint32_t src555 = (nibble << 16) | faded;

    uint32_t dst = *acc;
    uint32_t notDst = ~dst;
    uint32_t diff = (((notDst ^ src555) & 0x7bdeu) + (notDst & src555) * 2u) >> 5;
    diff &= 0x421u;
    diff = (diff + 0x3defu) ^ 0x3defu;

    uint32_t result = (diff | dst) - (diff | src555);
    *acc = (uint16_t)result;
    return result;
}

/* transforms a 24-bit RGB value through lookup tables and blends it into an output pixel */
GAME_FN(0x51e0d0, THISCALL, uint32_t, Tinted24_Sub,
        (const uint32_t *self, uint8_t *out, const uint32_t *in))
{
    uint32_t color = *in;
    uint32_t level = self[0] << 8;
    const uint8_t *mul = Pixel_MulTable;
    const uint8_t *alpha = Pixel_AlphaTable;

    uint32_t faded = (uint32_t)alpha[mul[level + (color & 0xffu)]]
                   | ((uint32_t)alpha[mul[level + ((color >> 8) & 0xffu)]] << 8)
                   | ((uint32_t)alpha[mul[level + ((color >> 16) & 0xffu)]] << 16);

    uint32_t dst_color = *(const uint32_t *)out & 0xffffffu;
    uint32_t inv = ~dst_color;
    uint32_t sat = ((((inv ^ faded) & 0xfefefeu) + ((inv & faded) << 1)) >> 8) & 0x010101u;
    sat = (sat + 0x7f7f7fu) ^ 0x7f7f7fu;

    uint32_t result = (dst_color | sat) - (faded | sat);

    *(uint16_t *)out = (uint16_t)result;
    out[2] = (uint8_t)(result >> 16);
    return result >> 16;
}

/* blends one 16-bit pixel through two indexed palette tables unless its low word matches the object's key */
GAME_FN(0x51e1c0, FASTCALL, void, Tinted565_AddKeyed, (uint8_t *self, uint32_t edx_unused, uint16_t *out, uint32_t *in))
{
    if (*(uint16_t *)in == FIELD(uint16_t, self, 4))
        return;

    uint32_t src = *(uint32_t *)in;
    uint32_t level = (uint32_t)*self << 8;
    const uint8_t *mulTable = (const uint8_t *)ADDR(Pixel_MulTable);

    uint32_t blue = mulTable[level + ((src >> 8) & 0xf8u)] & 0xf8u;
    uint32_t green = mulTable[level + ((src >> 3) & 0xfcu)] & 0xfcu;

    uint32_t packed = ((blue << 5) | green) << 3;
    packed |= mulTable[level + ((src & 0x1fu) << 3)] >> 3;

    uint32_t nibble = (src >> 16) & 0xfu;
    uint16_t faded = Pixel_Scale565[(nibble << 16) + packed];
    uint16_t dst = *out;

    uint32_t sum = ((uint32_t)(faded ^ dst) >> 1) & 0x7befu;
    sum += (uint32_t)(faded & dst);
    sum &= 0x8410u;
    sum = (sum + 0x3df0u) & 0xffffu;

    if (sum & 0x8000u)
        sum = (sum >> 5) | 0xf800u;
    else
        sum >>= 5;

    sum &= 0xfbffu;
    sum += 0x200u;
    sum ^= 0x3efu;

    *out = (uint16_t)(((uint32_t)faded - sum + (uint32_t)dst) | sum);
}

/* Blends a 16-bit value through lookup tables, skipping when the key matches self+4. */
GAME_FN(0x51e2a0, THISCALL, uint32_t, Tinted555_AddKeyed, (uint8_t *self, uint16_t *acc, uint32_t *color)) {
    if (*(const uint16_t *)color == FIELD(uint16_t, self, 4))
        return (uint32_t)(uintptr_t)color;

    uint32_t src = *color;
    uint32_t level = (uint32_t)*self << 8;
    const uint8_t *mulTable = (const uint8_t *)ADDR(Pixel_MulTable);

    uint32_t blue = mulTable[level + ((src >> 7) & 0xf8u)] & 0xf8u;
    uint32_t green = mulTable[level + ((src >> 2) & 0xf8u)] & 0xf8u;
    uint32_t red = mulTable[level + (((src & 0xffu) << 3) & 0xffu)];

    uint32_t rgb = (((blue << 5) | green) << 2) | (red >> 3);
    rgb &= 0xffffu;

    uint32_t nibble = (src >> 16) & 0xfu;
    uint16_t faded = Pixel_Scale555[(nibble << 16) + rgb];

    uint16_t dst = *acc;
    uint32_t sum = (((uint32_t)(faded ^ dst) & 0x7bdeu) + ((uint32_t)(faded & dst) << 1)) >> 5;
    sum &= 0x421u;
    sum = (sum + 0x3defu) ^ 0x3defu;

    uint32_t result = ((uint32_t)faded - sum + (uint32_t)dst) | sum;
    *acc = (uint16_t)result;
    return result;
}

/* blends one 24-bit pixel through the object's palette tables unless it matches the key */
GAME_FN(0x51e380, THISCALL, uint32_t, Tinted24_AddKeyed, (Tint *tint, uint32_t *dst, uint32_t *src))
{
    uint32_t color = *src;
    if (((tint->key ^ color) & 0xffffff) == 0)
        return color;

    const uint8_t *mul = (const uint8_t *)ADDR(Pixel_MulTable);
    const uint8_t *alpha = (const uint8_t *)ADDR(Pixel_AlphaTable);

    uint32_t base = tint->level << 8;
    uint32_t tinted = alpha[mul[base + (uint8_t)color]]
                   | (alpha[mul[base + (uint8_t)(color >> 8)]] << 8)
                   | (alpha[mul[base + (uint8_t)(color >> 16)]] << 16);

    uint32_t prev = *dst & 0xffffff;
    uint32_t half = ((tinted ^ prev) & 0xfefefe) + ((tinted & prev) << 1);
    half = ((half >> 8) & 0x010101) + 0x7f7f7f;
    half ^= 0x7f7f7f;

    uint32_t result = ((tinted - half) + prev) | half;
    FIELD(uint16_t, dst, 0) = (uint16_t)result;
    FIELD(uint8_t, dst, 2) = (uint8_t)(result >> 16);
    return result >> 16;
}

/* converts a 32-bit source pixel into a 16-bit destination pixel using per-object and global lookup tables */
GAME_FN(0x51e480, THISCALL, uint32_t, Tinted565_SubKeyed,
        (const Tint *self, uint16_t *dst, const uint32_t *src))
{
    if (*(const uint16_t *)src == (uint16_t)self->key)
        return (uint32_t)(uintptr_t)src;

    uint32_t pixel = *src;
    uint32_t level = (uint32_t)*(const uint8_t *)self << 8;
    const uint16_t *shades = (const uint16_t *)ADDR(Pixel_Scale565);

    uint32_t red = Pixel_MulTable[level + ((pixel >> 8) & 0xf8)] & 0xf8;
    uint32_t green = Pixel_MulTable[level + ((pixel >> 3) & 0xfc)] & 0xfc;
    uint32_t blue = Pixel_MulTable[level + (((pixel & 0xff) << 3) & 0xff)] >> 3;

    uint32_t entry = (((red << 5) | green) << 3) | blue;
    uint32_t bank = ((pixel >> 16) & 0xf) << 16;
    uint32_t color = bank | shades[bank + entry];

    uint32_t old = *dst;

    uint32_t blend = (~old) >> 1;
    blend &= 0x7bef;
    uint32_t half = color >> 1;
    half &= 0x7bef;
    blend ^= half;
    blend += (~old) & color;
    blend &= 0xffff8410;

    uint16_t packed = (uint16_t)((blend + 0x3df0) & 0xffff);
    uint16_t carry = packed >> 5;
    if (packed & 0x8000)
        carry |= 0xf800;
    uint32_t tint = (uint32_t)(carry & 0xfbff);
    tint = (tint + 0x200) ^ 0x3ef;

    uint32_t out = (tint | old) - (tint | color);
    *dst = (uint16_t)out;
    return out;
}

/* palette-keyed pixel blend using a byte lookup table and a word lookup table */
GAME_FN(0x51e570, THISCALL, uint32_t, Tinted555_SubKeyed,
        (Tint *self, uint16_t *dst, const uint32_t *src))
{
    if (*(const uint16_t *)src == (uint16_t)self->key)
        return (uint32_t)(uintptr_t)src;

    uint32_t pixel = *src;
    uint32_t row = (self->level & 0xff) << 8;

    uint32_t red = Pixel_MulTable[row + ((pixel >> 7) & 0xf8)] & 0xf8;
    uint32_t green = Pixel_MulTable[row + ((pixel >> 2) & 0xf8)] & 0xf8;
    uint32_t blue = Pixel_MulTable[row + ((pixel << 3) & 0xff)] >> 3;

    uint32_t entry = (((red << 5) | green) << 2) | blue;
    uint32_t hi = (pixel >> 16) & 0xf;
    uint32_t color = (hi << 16) | (uint32_t)Pixel_Scale555[(hi << 16) | entry];

    uint32_t old = *dst;
    uint32_t x = (((~old ^ color) & 0x7bde) + (~old & color) * 2) >> 5;
    x = ((x & 0x421) + 0x3def) ^ 0x3def;

    uint32_t out = (x | old) - (x | color);
    *dst = (uint16_t)out;
    return out;
}

/* blends a 24-bit source pixel through two byte tables, keyed on the low 24 bits */
GAME_FN(0x51e650, THISCALL, uint32_t, Tinted24_SubKeyed,
        (Tint *self, uint32_t *dst, const uint32_t *src))
{
    uint32_t pixel = *src;
    if (((self->key ^ pixel) & 0x00ffffff) == 0)
        return pixel;

    uint32_t row = self->level << 8;
    uint8_t red = Pixel_MulTable[row + (uint8_t)pixel];
    uint8_t green = Pixel_MulTable[row + (uint8_t)(pixel >> 8)];
    uint8_t blue = Pixel_MulTable[row + (uint8_t)(pixel >> 16)];

    uint32_t color = (uint32_t)Pixel_AlphaTable[red]
        | (uint32_t)Pixel_AlphaTable[green] << 8
        | (uint32_t)Pixel_AlphaTable[blue] << 16;

    uint32_t old = *dst & 0x00ffffff;
    uint32_t d = (((~old ^ color) & 0x00fefefe) + (~old & color) * 2) >> 8;
    d = ((d & 0x00010101) + 0x007f7f7f) ^ 0x007f7f7f;

    uint32_t out = (old | d) - (color | d);
    *(uint16_t *)dst = (uint16_t)out;
    *((uint8_t *)dst + 2) = (uint8_t)(out >> 16);
    return out >> 16;
}

GAME_EMPTY_INIT(0x51e760, Polygon_StaticInit)

static uint32_t clamp8(uint32_t sum) { return sum > 0xff ? 0xff : sum; }

/* saturating RGB565 color addition: *self += *other, per channel */
GAME_FN(0x51e790, THISCALL, uint16_t*, Color565_AddSat, (uint16_t *self, uint16_t *other)) {
    uint32_t a = *self;
    uint32_t b = *other;

    uint32_t red = clamp8(((a >> 8) & 0xf8) + ((b >> 8) & 0xf8)) & 0xf8;
    uint32_t green = clamp8(((a >> 3) & 0xfc) + ((b >> 3) & 0xfc)) & 0xfc;
    uint32_t blue = clamp8((((a & 0xff) << 3) & 0xff) + (((b & 0xff) << 3) & 0xff)) >> 3;

    *self = (uint16_t)((red << 8) | (green << 3) | blue);
    return self;
}

/* adds two 15-bit RGB555 colors with per-channel saturation and stores the result in self */
GAME_FN(0x51e830, THISCALL, uint16_t *, Color555_AddSat, (uint16_t *self, uint16_t *other)) {
    uint16_t self_color = *self;
    uint16_t other_color = *other;

    uint16_t red = (uint16_t)(((self_color >> 7) & 0xF8) + ((other_color >> 7) & 0xF8));
    if (red > 0xFF) {
        red = 0xFF;
    }
    uint8_t red_out = (uint8_t)red & 0xF8;

    uint16_t green = (uint16_t)(((self_color >> 2) & 0xF8) + ((other_color >> 2) & 0xF8));
    if (green > 0xFF) {
        green = 0xFF;
    }
    uint8_t green_out = (uint8_t)green & 0xF8;

    uint8_t blue_self = (uint8_t)self_color << 3;
    uint8_t blue_other = (uint8_t)other_color << 3;
    uint16_t blue = (uint16_t)((uint16_t)blue_self + (uint16_t)blue_other);
    if (blue > 0xFF) {
        blue = 0xFF;
    }
    uint8_t blue_out = (uint8_t)(blue >> 3);

    *self = (uint16_t)(((uint32_t)red_out << 7) | ((uint32_t)green_out << 2) | blue_out);
    return self;
}

/* adds two RGB colors with each channel clamped to 255, and sets alpha to 255 */
GAME_FN(0x51e8e0, THISCALL, uint32_t, Color32_AddSat, (uint8_t *self, uint8_t *other)) {
    uint32_t sum2 = self[2] + other[2];
    if (sum2 > 0xff) sum2 = 0xff;

    uint32_t sum1 = self[1] + other[1];
    if (sum1 > 0xff) sum1 = 0xff;

    uint32_t sum0 = self[0] + other[0];
    if (sum0 > 0xff) sum0 = 0xff;

    self[2] = (uint8_t)sum2;
    self[1] = (uint8_t)sum1;
    self[0] = (uint8_t)sum0;
    self[3] = 0xff;
    return (uint32_t)(uintptr_t)self;
}

/* adds two RGB colors and clamps each channel to 255, writing an opaque alpha byte */
GAME_FN(0x51e940, THISCALL, uint32_t, Color32_AddSatBgr, (uint8_t *self, const uint8_t *other)) {
    uint32_t red = self[0] + other[0];
    uint32_t green = self[1] + other[1];
    uint32_t blue = self[2] + other[2];

    if (red > 0xff) red = 0xff;
    if (green > 0xff) green = 0xff;
    if (blue > 0xff) blue = 0xff;

    self[0] = (uint8_t)red;
    self[1] = (uint8_t)green;
    self[2] = (uint8_t)blue;
    self[3] = 0xff;
    return (uint32_t)(uintptr_t)self;
}

/* component-wise positive RGB565 difference of two colors, stored into the first */
GAME_FN(0x51e9a0, THISCALL, uint16_t *, Color565_SubSat, (uint16_t *self, uint16_t *other)) {
    uint32_t a = *self;
    uint32_t b = *other;

    uint32_t red = ((a >> 8) & 0xf8) - ((b >> 8) & 0xf8);
    if ((uint16_t)red > 0xff) red = 0;

    uint32_t green = ((a >> 3) & 0xfc) - ((b >> 3) & 0xfc);
    if ((uint16_t)green > 0xff) green = 0;

    uint32_t blue = (((a & 0xff) << 3) & 0xff) - (((b & 0xff) << 3) & 0xff);
    if ((uint16_t)blue > 0xff) blue = 0;

    *self = (uint16_t)(((((red & 0xf8) << 5) | (green & 0xfc)) << 3) | ((blue >> 3) & 0x1f));
    return self;
}

/* saturating per-channel subtraction of two 5-5-5 packed colors */
GAME_FN(0x51ea40, THISCALL, uint16_t *, Color555_SubSat, (uint16_t *self, uint16_t *other)) {
    uint32_t otherPixel = *other;
    uint32_t selfPixel = *self;

    uint16_t red = (uint16_t)(((selfPixel >> 7) & 0xf8) - ((otherPixel >> 7) & 0xf8));
    if (red > 0xff) red = 0;

    uint16_t green = (uint16_t)(((selfPixel >> 2) & 0xf8) - ((otherPixel >> 2) & 0xf8));
    if (green > 0xff) green = 0;

    uint16_t blue = (uint16_t)(((uint8_t)((uint8_t)selfPixel << 3)) - ((uint8_t)((uint8_t)otherPixel << 3)));
    if (blue > 0xff) blue = 0;

    uint32_t redField = red & 0xf8;
    uint32_t greenField = green & 0xf8;
    uint32_t blueField = blue >> 3;

    *self = (uint16_t)(((((redField << 5) | greenField) << 2) | blueField) & 0xffff);
    return self;
}

/* subtracts three byte channels from another color, clamping negative differences to zero, and sets the fourth byte to 0xff */
GAME_FN(0x51eaf0, THISCALL, uint8_t *, Color32_SubSat, (uint8_t *self, uint8_t *other)) {
    uint16_t diff2 = (uint16_t)(self[2] - other[2]);
    if (diff2 > 0xff) diff2 = 0;

    uint16_t diff1 = (uint16_t)(self[1] - other[1]);
    if (diff1 > 0xff) diff1 = 0;

    uint16_t diff0 = (uint16_t)(self[0] - other[0]);
    if (diff0 > 0xff) diff0 = 0;

    self[1] = (uint8_t)diff1;
    self[2] = (uint8_t)diff2;
    self[0] = (uint8_t)diff0;
    self[3] = 0xff;
    return self;
}

/* per-channel unsigned difference of two RGB triplets, clamping negatives to 0, then alpha set to 0xff */
GAME_FN(0x51eb50, THISCALL, void, Color32_SubSatBgr, (uint8_t *self, uint8_t *other)) {
    uint16_t blue = (uint16_t)(self[0] - other[0]);
    uint16_t green = (uint16_t)(self[1] - other[1]);
    uint16_t red = (uint16_t)(self[2] - other[2]);
    if (blue > 0xff) blue = 0;
    if (green > 0xff) green = 0;
    if (red > 0xff) red = 0;
    self[1] = (uint8_t)green;
    self[0] = (uint8_t)blue;
    self[2] = (uint8_t)red;
    self[3] = 0xff;
}
