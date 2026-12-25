/* Single pixel copies and conversions */
#include "../pixels.h"

/* Stores a 555 color with its alpha set to opaque. Reads the color first, in case src aliases self. */
GAME_FN(0x4b1120, THISCALL, void *, Pixel16A_SetOpaque, (uint8_t *self, const uint16_t *src)) {
    uint16_t color = *src;
    self[2] = 0x0f;
    *(uint16_t *)self = color;
    return self;
}

/* Nearest system palette index. */
GAME_FN(0x4b1140, THISCALL, void, Pixel8_From555, (uint8_t *self, uint16_t *src)) {
    uint32_t color = *src;
    *self = *(uint8_t *)(ADDR(Palette_Nearest555) + color);
}

/* copies a 3-byte value from the stack argument into this */
GAME_FN(0x4b1700, THISCALL, uint32_t, Pixel16A_Copy, (uint8_t *dst, const uint8_t *src)) {
    *(uint16_t *)dst = *(const uint16_t *)src;
    dst[2] = src[2];
    return (uint32_t)dst;
}

typedef struct TripleByte { uint8_t b0, b1, b2; } TripleByte;
_Static_assert(offsetof(TripleByte, b0) == 0 && offsetof(TripleByte, b1) == 1 && offsetof(TripleByte, b2) == 2, "TripleByte");

/* copies a 3-byte struct from src to dst, returns dst */
GAME_FN(0x4b1720, THISCALL, uint32_t, Pixel24_Copy, (TripleByte *self, TripleByte *src)) {
    self->b2 = src->b2;
    self->b1 = src->b1;
    self->b0 = src->b0;
    return (uint32_t)self;
}

/* copies 3 bytes between possibly overlapping buffers, returning the destination */
GAME_FN(0x4b1740, THISCALL, uint32_t, Pixel24_CopyBytewise, (uint8_t *dst, uint8_t *src)) {
    volatile uint8_t *d = dst;
    const volatile uint8_t *s = src;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    return (uint32_t)dst;
}

/* sets three color bytes and zeroes the alpha byte */
GAME_FN(0x4c30e0, THISCALL, void, Pixel32_SetNoAlpha, (uint8_t *self, uint8_t a, uint8_t b, uint8_t c)) {
    self[0] = a;
    self[1] = b;
    self[2] = c;
    self[3] = 0;
}

/* sets three color bytes in reverse order and an opaque alpha byte */
GAME_FN(0x4c3860, THISCALL, void, Pixel32_SetReversed, (uint8_t *self, uint32_t a, uint32_t b, uint32_t c)) {
    self[2] = (uint8_t)a;
    self[1] = (uint8_t)b;
    self[0] = (uint8_t)c;
    self[3] = 0xff;
}

/* sets the red, green and blue bytes of an opaque color */
GAME_FN(0x4c4850, THISCALL, void, Pixel32_Set, (uint8_t *self, uint32_t r, uint32_t g, uint32_t b)) {
    self[0] = (uint8_t)r;
    self[1] = (uint8_t)g;
    self[2] = (uint8_t)b;
    self[3] = 0xff;
}

/* stores the source pixel at dst only when it differs from this key, repacking it on the way (a no-op for 565) */
GAME_FN(0x4c74c0, THISCALL, void, Keyed565_Copy, (uint16_t *self, uint16_t *dst, const uint16_t *src)) {
    uint32_t v = *src;
    if (v != *self) {
        uint32_t red = (v >> 8) & 0xf8;
        uint32_t green = (v >> 3) & 0xfc;
        FIELD(uint16_t, dst, 0) = red << 8 | green << 3 | (v & 0x1f);
    }
}

/* stores the source pixel at out only when it differs from this key, keeping the 15 colour bits */
GAME_FN(0x4c7500, THISCALL, void, Keyed555_Copy, (uint16_t *self, uint16_t *out, const uint16_t *src)) {
    uint16_t v = *src;
    if (v != *self) {
        *out = v & 0x7fff;
    }
}

/* copies the low 3 bytes of *src into dst when they differ from this->first 3 bytes */
GAME_FN(0x4c7540, THISCALL, void, Keyed24_Copy, (uint32_t *self, uint8_t *dst, uint32_t *src)) {
    if ((*src ^ *self) & 0xffffff) {
        uint8_t srcByte0 = (uint8_t)*src;
        uint8_t srcByte1 = *((uint8_t *)src + 1);
        uint8_t srcByte2 = *((uint8_t *)src + 2);
        dst[2] = srcByte2;
        dst[1] = srcByte1;
        dst[0] = srcByte0;
    }
}

/* copies the low 3 bytes of *src to dst when they differ from this key */
GAME_FN(0x4c7570, THISCALL, void, Keyed24_CopyBytewise,
        (const uint32_t *self, uint8_t *dst, const uint32_t *src))
{
    uint32_t color = *src;
    if ((color ^ *self) & 0xffffff) {
        dst[0] = (uint8_t)color;
        dst[1] = (uint8_t)(color >> 8);
        dst[2] = (uint8_t)(color >> 16);
    }
}

/* if the low 24 bits of *src differ from the key in *this, copies src's first 3 bytes to dst and makes dst transparent */
GAME_FN(0x4c75a0, THISCALL, uint32_t, Keyed32_Copy, (const uint8_t *self, uint8_t *dst, const uint8_t *src)) {
    uint32_t src_word = *(const uint32_t *)src;
    if ((src_word ^ *(const uint32_t *)self) & 0xffffff) {
        dst[2] = (uint8_t)(src_word >> 16);
        dst[1] = (uint8_t)(src_word >> 8);
        dst[0] = (uint8_t)src_word;
        dst[3] = 0;
        return (uint32_t)dst;
    }
    return (uint32_t)src;
}

GAME_EMPTY_INIT(0x4c75d0, Pixel_StaticInit)

/* converts a 565 pixel to the 555 layout in *dst */
GAME_FN(0x4c7600, THISCALL, void, Pixel555_From565, (uint16_t *dst, const uint16_t *src)) {
    uint32_t v = *src;
    uint32_t red = (v >> 8) & 0xf8;
    uint32_t green = (v >> 3) & 0xf8;
    *dst = red << 7 | green << 2 | (v & 0x1f);
}

/* expands a 565 pixel into three bytes in blue, green, red order, returning self */
GAME_FN(0x4c7640, THISCALL, uint32_t, Pixel24_Bgr565, (uint8_t *self, const uint16_t *src)) {
    uint16_t v = *src;
    self[1] = (uint8_t)((v >> 3) & 0xfc);
    self[2] = (uint8_t)((v >> 8) & 0xf8);
    self[0] = (uint8_t)(v << 3);
    return (uint32_t)(uintptr_t)self;
}

/* expands a 565 pixel into three bytes in red, green, blue order */
GAME_FN(0x4c7680, THISCALL, void, Pixel24_From565, (uint8_t *self, const uint16_t *src)) {
    uint16_t v = *src;
    self[1] = (v >> 3) & 0xfc;
    self[0] = (v >> 8) & 0xf8;
    self[2] = v << 3;
}

/* expands a 565 pixel into blue, green, red and opaque, returning the destination pointer */
GAME_FN(0x4c76c0, THISCALL, uint32_t, Pixel32_Bgr565, (uint8_t *dst, const uint16_t *src)) {
    uint8_t lo = *(const uint8_t *)src;
    uint16_t v = *src;
    uint8_t blue = (uint8_t)(lo << 3);
    uint8_t green = (uint8_t)((v >> 3) & 0xfc);
    uint8_t red = (uint8_t)((v >> 8) & 0xf8);

    dst[1] = green;
    dst[2] = red;
    dst[0] = blue;
    dst[3] = 0;
    return (uint32_t)dst;
}

/* expands a 565 pixel into four bytes in red, green, blue, zero order, returning dst */
GAME_FN(0x4c7700, THISCALL, uint8_t *, Pixel32_From565, (uint8_t *dst, const uint16_t *src)) {
    uint16_t v = *src;
    dst[1] = (v >> 3) & 0xfc;
    dst[0] = (v >> 8) & 0xf8;
    dst[2] = v << 3;
    dst[3] = 0;
    return dst;
}

/* shifts a 15-bit RGB555 pixel into a 5-6-5 pixel */
GAME_FN(0x4c7740, THISCALL, uint32_t, Pixel565_From555, (uint16_t *self, uint16_t *src)) {
    uint32_t color = *src;
    uint32_t moved = (color >> 7) & 0xf8;
    uint32_t spread = (color >> 2) & 0xf8;

    moved = (moved << 5) | spread;
    color = (moved << 3) | (color & 0x1f);
    *self = (uint16_t)color;

    return (uint32_t)self;
}

/* expands a packed 15-bit RGB555 color into the three bytes of a 24-bit pixel, red last */
GAME_FN(0x4c7780, THISCALL, uint32_t, Pixel24_Bgr555, (uint8_t *out, const uint16_t *in)) {
    uint16_t color = *in;
    uint8_t blue = *(const uint8_t *)in << 3;
    uint8_t green = (color >> 2) & 0xf8;
    uint8_t red = (color >> 7) & 0xf8;

    out[2] = red;
    out[1] = green;
    out[0] = blue;
    return (uint32_t)out;
}

/* packs the three source bytes into a 16-bit 5-6-5 value at dst */
GAME_FN(0x4c77b0, THISCALL, void, Pixel565_From24, (uint16_t *dst, uint8_t *src)) {
    struct color c = { src[2], src[1], src[0] };
    *dst = pack(RGB565, c);
}

/* packs three source bytes into a 15-bit RGB555 value at dst */
GAME_FN(0x4c77f0, FASTCALL, uint32_t, Pixel555_From24, (uint16_t *dst, uint32_t unused_edx, uint8_t *src)) {
    uint8_t blue = src[0];
    uint8_t green = src[1];
    uint8_t red = src[2];
    uint32_t value = ((uint32_t)(red & 0xf8) << 5) | (uint32_t)(green & 0xf8);
    value = (value << 2) | (uint32_t)(blue >> 3);
    *dst = (uint16_t)value;
    (void)unused_edx;
    return (uint32_t)dst;
}

/* fills a 256-entry ramp: color0 up to start, a line to color1 at end, then color1 */
GAME_FN(0x4cd6b0, THISCALL, uint32_t, Palette_BuildRamp,
        (uint8_t *self, int32_t start, int32_t end, int32_t color0, int32_t color1))
{
    for (int32_t i = 0; i <= start && i < 0x100; i++)
        self[i] = (uint8_t)color0;

    for (int32_t i = start + 1; i < end && i < 0x100; i++) {
        int32_t value = (color1 - color0) * (i - start) / (end - start) + color0;
        self[i] = value < 0 ? 0 : value > 0xff ? 0xff : (uint8_t)value;
    }

    for (int32_t i = end < 0 ? 0 : end; i < 0x100; i++)
        self[i] = (uint8_t)color1;

    return (uint32_t)self;
}

/* stores three values into the object at offsets 0, 4 and 8; returns the object */
GAME_FN(0x4ce7e0, THISCALL, void *, Triple_Set, (uint32_t *self, uint32_t a, uint32_t b, uint32_t c)) {
    self[0] = a;
    self[1] = b;
    self[2] = c;
    return self;
}

/* replaces the red bits 10..14 of a 555 word with the top 5 bits of param, keeping the low 10 bits */
GAME_FN(0x4ee5c0, THISCALL, uint32_t, Pixel555_SetRed, (uint16_t *self, uint32_t param)) {
    uint16_t old = *self;
    *self = (uint16_t)(((param & 0xf8) << 7) | (old & 0x3ff));
    return old & 0x3ff;
}

/* updates the green field of a 555 word from the low bits of param */
GAME_FN(0x4ee5e0, THISCALL, void, Pixel555_SetGreen, (uint16_t *self, uint32_t param)) {
    *self = (uint16_t)(((param & 0xfc) << 2) | (*self & 0x7c1f));
}

/* replaces the green bits 5..10 of a 565 word with bits 2..7 of param */
GAME_FN(0x4ee600, FASTCALL, void, Pixel565_SetGreen, (uint16_t *self, uint32_t edx_unused, uint32_t param)) {
    (void)edx_unused;
    *self = (uint16_t)(((param & 0xfc) << 3) | (*self & 0xf81f));
}

/* averages two 565 pixels 50/50 in place, saturating each channel */
GAME_FN(0x4ee620, THISCALL, void, Pixel565_AddSat, (uint16_t *dst, uint16_t *src)) {
    uint32_t a = *src;
    uint32_t b = *dst;
    uint32_t carry = ((((a ^ b) >> 1) & 0x7bef) + (a & b)) & 0x8410;
    int16_t sum = (int16_t)(carry + 0x3df0);
    uint32_t mask = ((((uint32_t)(int32_t)(sum >> 5)) & 0xfbff) + 0x200) ^ 0x3ef;
    *dst = (uint16_t)(((a - mask) + b) | mask);
}

/* builds a 565 pixel from param's red bits and the pair's low 11 bits, then writes it to both halves */
GAME_FN(0x4ee670, THISCALL, void, PixelPair565_SetRed, (uint32_t *self, uint32_t param)) {
    uint32_t pixel = ((param & 0xf8) << 8) | (*self & 0x7ff);
    *self = (pixel << 16) + pixel;
}

/* Sets the green field (bits 5..10) of both packed 565 pixels from bits 2..7 and duplicates the low word */
GAME_FN(0x4ee6a0, THISCALL, uint32_t, PixelPair565_SetGreen, (uint32_t *self, uint32_t param)) {
    uint32_t value = ((param & 0xfc) << 3) | (*self & 0xf81f);
    *self = (value << 16) + value;
    return value;
}

/* Sets the blue field (bits 0..4) of both packed 565 pixels and duplicates the low word */
GAME_FN(0x4ee6d0, THISCALL, void, PixelPair565_SetBlue, (uint32_t *self, uint32_t param)) {
    uint32_t value = ((param & 0xff) >> 3) | (*self & 0xffe0);
    *self = (value << 16) + value;
}

/* Averages two packed pairs of 565 pixels, channel by channel */
GAME_FN(0x4ee700, THISCALL, void, PixelPair565_AddSat, (uint32_t *self, uint32_t *other)) {
    uint32_t pixels = *self;
    uint32_t blended = *other;

    uint32_t round = ((((pixels ^ blended) >> 1) & 0x7bef7bef) + (pixels & blended)) & 0x84108410;
    round = (uint32_t)((int32_t)(round + 0x3df7bdf0) >> 5);
    round &= 0xfbff7bff;
    round = (round + 0x2004200) ^ 0x3ef7bef;
    *self = ((blended - round) + pixels) | round;
}

/* Sets the red field (bits 10..14) of both packed 555 pixels from bits 3..7 and duplicates the low word */
GAME_FN(0x4ee750, THISCALL, uint32_t, PixelPair555_SetRed, (uint32_t *self, uint32_t param)) {
    uint32_t value = ((param & 0xf8) << 7) | (*self & 0x3ff);
    *self = value * 0x10001;
    return value;
}

/* Sets the green field (bits 4..9) of both packed 555 pixels and duplicates the low word */
GAME_FN(0x4ee780, THISCALL, uint32_t, PixelPair555_SetGreen, (uint32_t *self, uint32_t param)) {
    uint32_t value = ((param & 0xfc) << 2) | (*self & 0x7c1f);
    *self = value + (value << 16);
    return value;
}

/* Sets the blue field (bits 0..4) of both packed 555 pixels and duplicates the low word */
GAME_FN(0x4ee7b0, THISCALL, void, PixelPair555_SetBlue, (uint32_t *self, uint32_t param)) {
    uint32_t value = ((param & 0xff) >> 3) | (*self & 0x7fe0);
    *self = (value << 16) + value;
}

/* stores a 24-bit value: word at offset 0, then byte at offset 2 */
GAME_FN(0x4f6bb0, THISCALL, void, Pixel24_Store, (void *self, uint32_t value)) {
    FIELD(uint16_t, self, 0) = (uint16_t)value;
    FIELD(uint8_t, self, 2) = (uint8_t)(value >> 16);
}
