/* pixels of the software drawing: the formats, the tables made at start-up, and mixing two pixels */
#ifndef PIXELS_H
#define PIXELS_H
#include "decomp.h"

enum { RGB565 = 3, RGB555, RGB24, BGR24, RGB32, BGR32, ALPHA565 = 10, ALPHA555, RGBA32, BGRA32 };   /* 565 and 555 with opacity: the low 4 bits of byte 2 */

struct surface { int32_t unk0, base, pitch, clip[4]; };

#define S16 (*(const uint16_t *)s)
#define S32 (*(const uint32_t *)s)
#define D16 (*(uint16_t *)d)
#define D32 (*(uint32_t *)d)
#define OPAQUE16 (S16 != (uint16_t)key)
#define OPAQUE24 ((S32 ^ key) & 0xffffff)
#define OPAQUE32 (S32 != key)

static inline int is_555(int format) { return format == RGB555 || format == ALPHA555; }
static inline int is_16bit(int format) { return format == RGB565 || format == ALPHA565 || is_555(format); }
static inline int is_bgr(int format) { return format == BGR24 || format == BGR32 || format == BGRA32; }
static inline int has_alpha(int format) { return format >= ALPHA565; }
static inline int pixel_size(int format) { return format < RGB24 ? 2 : format < RGB32 ? 3 : 4; }

struct color { uint8_t r, g, b; };
static inline struct color unpack(int format, uint16_t p) {
    if (is_555(format)) return (struct color){ p >> 7 & 0xf8, p >> 2 & 0xf8, p << 3 };
    return (struct color){ p >> 8 & 0xf8, p >> 3 & 0xfc, p << 3 };
}
static inline uint16_t pack(int format, struct color c) {
    if (is_555(format)) return (c.r & 0xf8) << 7 | (c.g & 0xf8) << 2 | c.b >> 3;
    return (c.r & 0xf8) << 8 | (c.g & 0xfc) << 3 | c.b >> 3;
}
static inline struct color get_color(int format, const uint8_t *s) {
    if (is_16bit(format)) return unpack(format, S16);
    return is_bgr(format) ? (struct color){ s[0], s[1], s[2] } : (struct color){ s[2], s[1], s[0] };
}
static inline void set_color(int format, uint8_t *d, struct color c) {
    if (is_16bit(format)) { D16 = pack(format, c); return; }
    d[0] = is_bgr(format) ? c.r : c.b; d[1] = c.g; d[2] = is_bgr(format) ? c.b : c.r;
}
static inline uint8_t get_alpha(int format, const uint8_t *s) { return !has_alpha(format) ? 0xff : is_16bit(format) ? s[2] << 4 : s[3]; }

/* tables: colour differences by opacity, two for 16-bit pixels by 4 bits of opacity, a * b / 256 and its counterpart, and one that adjusts opacity */
#define DIFF_TABLE   0x60ef03
#define TABLE_565    0x62ee04
#define TABLE_555    0x82ee04
#define MUL_TABLE    ADDR(Pixel_MulTable)
#define INV_TABLE    ADDR(Pixel_InverseTable)
#define ALPHA_TABLE  ADDR(Pixel_AlphaTable)
#define TAB8(t, i) GAME_VAR(uint8_t, (t) + (i))

static inline void rgb(uint8_t *d, const uint8_t *s) { uint8_t r = s[0], g = s[1], b = s[2]; d[0] = r; d[1] = g; d[2] = b; }
static inline void bgr(uint8_t *d, const uint8_t *s) { uint8_t r = s[0], g = s[1], b = s[2]; d[0] = b; d[1] = g; d[2] = r; }

static inline void mix(uint8_t *d, uint8_t s, uint32_t a) { *d += TAB8(DIFF_TABLE, (a << 9) + s - *d); }
/* channel c first; from and to in the same order, or swapped */
static inline void mix_rgb(uint8_t *d, const uint8_t *s, uint32_t a, int c) { mix(d + c, s[c], a); mix(d + 1, s[1], a); mix(d + 2 - c, s[2 - c], a); }
static inline void mix_bgr(uint8_t *d, const uint8_t *s, uint32_t a, int c) { mix(d + c, s[2 - c], a); mix(d + 1, s[1], a); mix(d + 2 - c, s[c], a); }

static inline uint16_t mix16(uint32_t table, uint16_t s, uint16_t d, uint32_t a) {
    return GAME_VAR(uint16_t, table + ((a ^ 0xf0000) + d) * 2) + GAME_VAR(uint16_t, table + (a + s) * 2);
}
static inline uint8_t mix_part(uint8_t s, uint8_t d, uint8_t a) { return TAB8(MUL_TABLE, s + a) + TAB8(INV_TABLE, d + a); }
static inline uint16_t mix565(uint16_t s, uint16_t d, uint8_t a) {
    uint8_t r = mix_part(s >> 8 & 0xf8, d >> 8 & 0xf8, a) & 0xf8, g = mix_part(s >> 3 & 0xfc, d >> 3 & 0xfc, a) & 0xfc, b = mix_part(s << 3, d << 3, a) >> 3;
    return r << 8 | g << 3 | b;
}
static inline uint16_t mix555(uint16_t s, uint16_t d, uint8_t a) {
    uint8_t r = mix_part(s >> 7 & 0xf8, d >> 7 & 0xf8, a) & 0xf8, g = mix_part(s >> 2 & 0xf8, d >> 2 & 0xf8, a) & 0xf8, b = mix_part(s << 3, d << 3, a) >> 3;
    return r << 7 | g << 2 | b;
}

/* how opaque a pixel is: from its own alpha and the polygon's */
#define ALPHA_OF(own) TAB8(MUL_TABLE, ((own) << 8) + alpha)
#define ALPHA TAB8(ALPHA_TABLE, alpha)

/* a surface as an object. Both sides of a copy are locked while it runs */
struct object { uint32_t vtable, unk4, unk8; struct surface s; uint8_t unk28[0x4c]; uint32_t format; };
_Static_assert(offsetof(struct object, s) == 0xc && offsetof(struct object, format) == 0x74, "object");
static inline int lock(struct object *dst, struct object *src) {
    if (CALL(Surface_Lock, dst)) return 0;
    if (!CALL(Surface_Lock, src)) return 1;
    CALL(Surface_Unlock, dst);
    return 0;
}
static inline uint32_t unlock(struct object *dst, struct object *src, uint32_t result) { CALL(Surface_Unlock, src); CALL(Surface_Unlock, dst); return result; }
static inline uint32_t color_key(struct object *src) { return CALL_THIS(GAME_VAR(uint32_t, src->vtable + 0x74), src); }

#endif
