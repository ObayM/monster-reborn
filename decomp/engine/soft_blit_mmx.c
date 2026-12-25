/* Copying 32-bit pictures onto each other. The original does these with MMX: once from left to right and once mirrored for each thing to do with a pixel */
#include "../decomp.h"

struct rect { int left, top, right, bottom; };
struct picture {
    uint32_t unk0[2];
    uint8_t *pixels;
    struct rect clip;
    uint32_t unk1c[3];
    int pitch;
    uint32_t unk2c[9], key, unk54[5];
    struct rect src, dst;   /* what 4978d0 and 497c60 worked out for this copy */
    uint8_t unk88, unscaled;
    uint32_t x_err, x_rem, x_den, x_step, y_err, y_rem, y_den, y_step;
};
_Static_assert(offsetof(struct picture, pitch) == 0x28 && offsetof(struct picture, key) == 0x50 && offsetof(struct picture, src) == 0x68, "picture");
_Static_assert(offsetof(struct picture, unscaled) == 0x89 && offsetof(struct picture, x_err) == 0x8c, "picture");

enum { COPY, NO_ALPHA, KEEP_ALPHA, AVERAGE, ADD, SUB, LEVELS, OWN_ALPHA, OWN_LEVELS, BLACK, OP = 15, KEY = 16, MIRROR = 32 };
struct levels { uint32_t from, to; const uint32_t *from_table, *to_table; };

#define INLINE static inline __attribute__((always_inline))

INLINE int limit(int c) { return c < 0 ? 0 : c > 255 ? 255 : c; }

INLINE uint32_t blend(int how, uint32_t s, uint32_t d, uint32_t key, struct levels at) {
    int op = how & OP;
    uint32_t own = s >> 24, out = 0;
    if (op == NO_ALPHA) s &= 0xffffff;
    if (how & KEY && s == key) return op == BLACK ? d & 0xff000000 : d;
    if (op == COPY || op == NO_ALPHA) return s;
    if (op == KEEP_ALPHA) return (s & 0xffffff) | (d & 0xff000000);
    if (op == BLACK) return d & 0xff000000;
    if (op == AVERAGE) return (s & d) + ((s ^ d) >> 1 & 0x7f7f7f);
    if (op == OWN_LEVELS) at.from = at.from_table[own], at.to = at.to_table[own];
    if (op == OWN_ALPHA) own += own == 255;
    for (int i = 0; i < 32; i += 8) {
        int a = s >> i & 0xff, b = d >> i & 0xff, c;
        if (op == ADD) c = a + b;
        else if (op == SUB) c = b - a;
        else if (op == OWN_ALPHA) c = i == 24 ? 0 : (a * own >> 8) + (b * (256 - own) >> 8);
        else c = (a * (at.from >> i & 0xff) >> 8) + (b * (at.to >> i & 0xff) >> 8);
        out |= (uint32_t)limit(c) << i;
    }
    return out;
}

INLINE void draw(struct picture *self, const struct picture *from, int how, int scaled, struct levels at) {
    int w = self->dst.right - self->dst.left, h = self->dst.bottom - self->dst.top, pitch = from->pitch, step = how & MIRROR ? -1 : 1;
    uint32_t key = from->key;
    uint8_t *to = self->pixels + self->dst.top * self->pitch + self->dst.left * 4;
    const uint8_t *row = from->pixels + self->src.top * pitch + (how & MIRROR ? self->src.right - 1 : self->src.left) * 4;
    if (self->unscaled == 1) {
        /* these write the pair before the last whole four 2 pixels too far right */
        int slips = w & 2 && (how == (COPY | MIRROR) || how == (NO_ALPHA | MIRROR) || how == (KEEP_ALPHA | MIRROR)), first = w & 1;
        for (; h; h--, to += self->pitch, row += pitch) {
            const uint32_t *s = (const uint32_t *)row;
            for (int i = 0; i < w; i++, s += step) {
                uint32_t *d = (uint32_t *)to + i + (slips && i >= first && i < first + 2 ? 2 : 0);
                *d = blend(how, *s, *d, key, at);
            }
        }
        return;
    }
    uint32_t y_err = self->y_err;
    for (; h; h--, to += self->pitch) {
        const uint32_t *s = (const uint32_t *)row;
        uint32_t x_err = self->x_err;
        for (int i = 0; i < w; i++) {
            uint32_t *d = (uint32_t *)to + i;
            *d = blend(scaled, *s, *d, key, at);
            s += step * (int)self->x_step;
            if (__builtin_add_overflow(x_err, self->x_rem, &x_err)) s += step, x_err -= self->x_den;
        }
        row += self->y_step * pitch;
        if (__builtin_add_overflow(y_err, self->y_rem, &y_err)) row += pitch, y_err -= self->y_den;
    }
}

/* SCALED: what the stretching half does, which isn't always the same */
#define SETUP(how) ((how) & MIRROR ? 0x497c60 : 0x4978d0)
#define DRAW(addr, how, scaled) \
GAME_FN(addr, THISCALL, uint32_t, Draw_##addr, (struct picture *self, void *from, int x, int y, struct rect *rect, int *size, struct rect *clip)) { \
    if (!CALL_THIS(SETUP(how), self, from, x, y, rect, size, clip)) draw(self, FIELD(struct picture *, from, 8), how, scaled, (struct levels){ 0 }); \
    return 0; \
}
#define DRAW_LEVELS(addr, how) \
GAME_FN(addr, THISCALL, uint32_t, Draw_##addr, (struct picture *self, void *from, int x, int y, uint32_t to_level, uint32_t from_level, struct rect *rect, int *size, struct rect *clip)) { \
    if (!CALL_THIS(SETUP(how), self, from, x, y, rect, size, clip)) draw(self, FIELD(struct picture *, from, 8), how, how, (struct levels){ from_level, to_level }); \
    return 0; \
}

DRAW(0x49ba50, COPY, COPY)
DRAW(0x49b800, COPY | KEY, COPY | KEY)
DRAW(0x49d150, COPY | MIRROR, COPY | MIRROR)
DRAW(0x49cef0, COPY | KEY | MIRROR, COPY | KEY | MIRROR)
DRAW(0x49bee0, AVERAGE, AVERAGE)
DRAW(0x49bc10, AVERAGE | KEY, AVERAGE | KEY)
DRAW(0x49d640, AVERAGE | MIRROR, AVERAGE | MIRROR)
DRAW(0x49d340, AVERAGE | KEY | MIRROR, AVERAGE | KEY | MIRROR)
DRAW_LEVELS(0x49c410, LEVELS)
DRAW_LEVELS(0x49c140, LEVELS | KEY)
DRAW_LEVELS(0x49db80, LEVELS | MIRROR)
DRAW_LEVELS(0x49d8d0, LEVELS | KEY | MIRROR)
DRAW(0x49c8d0, ADD, ADD)
DRAW(0x49c670, ADD | KEY, ADD | KEY)
DRAW(0x49e050, ADD | MIRROR, ADD | MIRROR)
DRAW(0x49dde0, ADD | KEY | MIRROR, ADD | KEY | MIRROR)
DRAW(0x49cd10, SUB, SUB)
DRAW(0x49cab0, SUB | KEY, SUB | KEY)
DRAW(0x49e4e0, SUB | MIRROR, SUB | MIRROR)
DRAW(0x49e260, SUB | KEY | MIRROR, SUB | KEY | MIRROR)
DRAW(0x4a2600, NO_ALPHA, NO_ALPHA)
DRAW(0x4a2390, NO_ALPHA | KEY, NO_ALPHA | KEY)
DRAW(0x4a30a0, NO_ALPHA | MIRROR, COPY | MIRROR)
DRAW(0x4a2e10, NO_ALPHA | KEY | MIRROR, NO_ALPHA | KEY | MIRROR)
DRAW(0x4a27f0, OWN_ALPHA, OWN_ALPHA)
DRAW(0x4a32b0, OWN_ALPHA | MIRROR, OWN_ALPHA | MIRROR)
DRAW(0x4a42d0, KEEP_ALPHA, COPY)
DRAW(0x4a4020, KEEP_ALPHA | KEY, BLACK)
DRAW(0x4a47b0, KEEP_ALPHA | MIRROR, KEEP_ALPHA | MIRROR)
DRAW(0x4a44e0, KEEP_ALPHA | KEY | MIRROR, KEEP_ALPHA | KEY | MIRROR)

/* how much each opacity leaves of the two pictures, from 0 to the given levels */
static void fill_levels(uint32_t *from_table, uint32_t *to_table, uint32_t to_level, uint32_t from_level) {
    for (uint32_t i = 0; i < 256; i++) {
        uint32_t n = i == 255 ? 256 : i, from = 0, to = 0;
        for (int c = 0; c < 24; c += 8) {
            uint32_t mask = c == 16 ? 0xffff : 0xff;
            from |= (n * (from_level >> c & mask) >> 8 & 0xff) << c;
            to |= (~(n * (255 - (to_level >> c & mask)) >> 8) & 0xff) << c;
        }
        from_table[i] = from;
        to_table[i] = to;
    }
}
#define DRAW_OWN_LEVELS(addr, how, from_table, to_table) \
GAME_FN(addr, THISCALL, uint32_t, Draw_##addr, (struct picture *self, void *from, int x, int y, uint32_t to_level, uint32_t from_level, struct rect *rect, int *size, struct rect *clip)) { \
    if (CALL_THIS(SETUP(how), self, from, x, y, rect, size, clip)) return 0; \
    fill_levels((uint32_t *)from_table, (uint32_t *)to_table, to_level, from_level); \
    draw(self, FIELD(struct picture *, from, 8), how, how, (struct levels){ 0, 0, (uint32_t *)from_table, (uint32_t *)to_table }); \
    return 0; \
}
DRAW_OWN_LEVELS(0x4a2a90, OWN_LEVELS, 0x5f4134, 0x5f4534)
DRAW_OWN_LEVELS(0x4a3570, OWN_LEVELS | MIRROR, 0x5f3934, 0x5f3d34)

INLINE uint32_t tint(struct picture *self, uint32_t color, const struct rect *rect, int op) {
    self->src = rect ? *rect : self->clip;
    if (rect && self->src.left > self->src.right) return 1;
    if (self->clip.left - self->src.left > 0) self->src.left = self->clip.left;
    if (self->clip.top - self->src.top > 0) self->src.top = self->clip.top;
    if (self->src.right - self->clip.right > 0) self->src.right = self->clip.right;
    if (self->src.bottom - self->clip.bottom > 0) self->src.bottom = self->clip.bottom;
    if (self->src.left >= self->src.right || self->src.top >= self->src.bottom) return 1;
    int w = self->src.right - self->src.left, h = self->src.bottom - self->src.top;
    uint8_t *row = self->pixels + self->src.top * self->pitch + self->src.left * 4;
    for (; h; h--, row += self->pitch)
        for (int i = 0; i < w; i++) ((uint32_t *)row)[i] = blend(op, color, ((uint32_t *)row)[i], 0, (struct levels){ 0 });
    return 0;
}

/* makes part of a picture lighter or darker */
GAME_FN(0x49e6f0, THISCALL, uint32_t, Lighten_0x49e6f0, (struct picture *self, uint32_t color, const struct rect *rect)) { return tint(self, color, rect, ADD); }
GAME_FN(0x49e850, THISCALL, uint32_t, Darken_0x49e850, (struct picture *self, uint32_t color, const struct rect *rect)) { return tint(self, color, rect, SUB); }
