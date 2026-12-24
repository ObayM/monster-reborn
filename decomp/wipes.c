/* Wipes: the ways a picture can appear (blinds, dither patterns, circles, waves). Every one draws the
 * picture src on the surface dst at (x, y) as far as it has got at time t, from 0 (nothing) to 0x100 (all of it). */
#include <math.h>
#include "decomp.h"

struct rect { int left, top, right, bottom; };
struct size { int w, h; };
struct wipe { uint32_t dst, src; int x, y; uint32_t mode, level, clip; };

#define METHOD(obj, off) GAME_VAR(uint32_t, GAME_VAR(uint32_t, obj) + (off))
#define TRUNC(v) ((int)(int64_t)(v))
#define COS(angle) (&GAME_VAR(int, 0xa52ee8))[(angle) & 0x1ff] /* 1 = 0x10000, a full turn = 0x200 */
#define RANDOM() (CALL_CDECL(0x5c3c02) & 255)

static int most(int a, int b) { return a > b ? a : b; }
static int least(int a, int b) { return a < b ? a : b; }

static uint32_t draw(const struct wipe *p, int x, int y, const struct rect *part, const struct size *size)
{
    switch (p->mode) {
    case 0: return CALL_THIS(METHOD(p->dst, 0xc), p->dst, p->src, x, y, part, size, p->clip);
    case 1: return CALL_THIS(METHOD(p->dst, 8), p->dst, p->src, x, y, part, size, p->clip);
    case 2: return CALL_THIS(METHOD(p->dst, 0x20), p->dst, p->src, x, y, p->level, part, size, p->clip);
    case 3: return CALL_THIS(METHOD(p->dst, 0x4c), p->dst, p->src, x, y, part, size, p->clip);
    }
    return 0;
}

/* the part of the picture at (left, top), drawn at (x, y) from the picture's own place and stretched to size */
static void piece(const struct wipe *p, int left, int top, int w, int h, int x, int y, const struct size *size)
{
    struct rect r;
    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), &r, left, top, left + w, top + h);
    draw(p, p->x + x, p->y + y, &r, size);
}

static void part(const struct wipe *p, int left, int top, int w, int h) { piece(p, left, top, w, h, left, top, NULL); }

static void make_cosines(uint32_t guard, uint32_t obj, uint32_t at_exit)
{
    if (GAME_VAR(uint8_t, guard) & 1) return;
    GAME_VAR(uint8_t, guard) |= 1;
    CALL_THIS(0x55dcf0, obj);
    CALL_CDECL(0x5c387c, at_exit);
}

static const uint8_t *ripple_table(void) { CALL_CDECL(0x558bc0); return GAME_VAR(const uint8_t *, 0xa52eb4); }

static int distance(int dx, int dy) { return TRUNC(sqrtl(dx * dx + dy * dy)); }

#define WIPE(addr, name) \
    static void name##_at(const struct wipe *p, int w, int h, int t); \
    GAME_FN(addr, CDECLCALL, uint32_t, name, (uint32_t dst, uint32_t src, int x, int y, int t, uint32_t mode, uint32_t level, uint32_t clip)) \
    { \
        struct wipe p = { dst, src, x, y, mode, level, clip }; \
        int w, h; \
        if (t <= 0) return 0; \
        if (t >= 0x100 && mode <= 3) return draw(&p, x, y, NULL, NULL); \
        CALL_THIS(METHOD(src, 0x38), src, &w, &h); \
        name##_at(&p, w, h, t); \
        return 0; \
    } \
    static void name##_at(const struct wipe *p, int w, int h, int t)

WIPE(0x54de30, Wipe_Mirror) { for (int i = 0; i < w; i++) piece(p, i, 0, 1, h, w - 1 - i, 0, NULL); }

/* a wave runs through the rows (or the columns) and makes them wider and narrower */
#define WAVE(i, count, k) (COS((i) * 256 / (count) - 0x80) * 2 * (long double)(k) * 1.52587890625e-05 + 1.0)

WIPE(0x54e230, Wipe_WavyRows)
{
    make_cosines(0xa52ed3, 0xa52ed2, 0x54e550);
    double k = (0x100 - t) * 0.00390625;
    for (int i = 0; i < h; i++) {
        long double f = WAVE(i, h, k);
        struct size size = { TRUNC(w * f), 1 };
        piece(p, 0, i, w, 1, -TRUNC((f - 1.0) * (w >> 1)), i, &size);
    }
}

WIPE(0x54e560, Wipe_WavyColumns)
{
    make_cosines(0xa52ed1, 0xa52ed0, 0x54e880);
    double k = (0x100 - t) * 0.00390625;
    for (int i = 0; i < w; i++) {
        long double f = WAVE(i, w, k);
        struct size size = { 1, TRUNC(h * f) };
        piece(p, i, 0, 1, h, i, -TRUNC((f - 1.0) * (h >> 1)), &size);
    }
}

WIPE(0x54eac0, Wipe_Jitter)
{
    int step = t < 0x80 ? 10 : t < 0xc8 ? 6 : t < 0xe6 ? 4 : 2;
    for (int y = 0; y < h; y += 2)
        for (int x = 0; x < w; x += 4) {
            int cw = least(4, w - x), ch = least(2, h - y), a = 0, b = 0;
            if ((int)RANDOM() > t) {
                a = (int)CALL_CDECL(0x5c3c02) % step;
                b = (int)CALL_CDECL(0x5c3c02) % step;
                if (x + a + cw > w) a = 0;
                if (y + b + ch > h) b = 0;
            }
            piece(p, x + a, y + b, cw, ch, x, y, NULL);
        }
}

WIPE(0x550470, Wipe_FromCorner)
{
    int n = most(w, h) * t >> 8, x = most(w - n, 0), y = most(h - n, 0);
    part(p, x, y, x + n > w ? w - x : n, y + n > h ? h - y : n);
}

WIPE(0x5506b0, Wipe_CombRows)
{
    int n = w * t >> 8;
    for (int y = 0; y < h; y += 2) {
        int x = most(w - n - 1, 0);
        part(p, 0, y, least(n, w), least(1, h - y));
        part(p, x, y + 1, w - x, least(1, h - y - 1));
    }
}

/* every fourth row from the left, the ones between from the right, then the rows left out the same way */
WIPE(0x550d40, Wipe_WeaveRows)
{
    int n = w * t >> 7;
    for (int y = 0; y < h; y += 4) {
        int x = most(w - n - 1, 0);
        part(p, 0, y, least(n, w), least(1, h - y));
        part(p, x, y + 2, w - x, least(1, h - y - 2));
    }
    if (t <= 0x80) return;
    n = (t - 0x80) * w >> 7;
    for (int y = 0; y < h; y += 4) {
        int x = most(w - n - 1, 0);
        part(p, 0, y + 1, least(n, w), least(1, h - y - 1));
        part(p, x, y + 3, w - x, least(1, h - y - 3));
    }
}

WIPE(0x5512e0, Wipe_WeaveColumns)
{
    int n = h * t >> 7;
    for (int x = 0; x < w; x += 4) {
        int y = most(h - n - 1, 0);
        part(p, x, 0, least(1, w - x), least(n, h));
        part(p, x + 2, y, least(1, w - x - 2), h - y);
    }
    if (t <= 0x80) return;
    n = (t - 0x80) * h >> 7;
    for (int x = 0; x < w; x += 4) {
        int y = most(h - n - 1, 0);
        part(p, x + 1, 0, least(1, w - x - 1), least(n, h));
        part(p, x + 3, y, least(1, w - x - 3), h - y);
    }
}

/* grows from the middle, with specks around the edge */
WIPE(0x551880, Wipe_SpeckledCircle)
{
    double r = (w + h) * t >> 8;
    for (int y = 0; y < h; y += 2)
        for (int x = 0; x < w; x += 2) {
            int dx = 2 * x - w, dy = 2 * y - h, cw = least(2, w - x), ch = least(2, h - y);
            if (r - sqrtl(dx * dx + dy * dy) >= RANDOM()) part(p, x, y, cw, ch);
        }
}

/* rises from the bottom with a few stray rows flying ahead of the edge */
WIPE(0x5524b0, Wipe_RiseWithStrays)
{
    int n = h * t >> 8, edge = h - n, top = most(edge, 0);
    part(p, 0, top, w, top + n > h ? h - top : n);
    for (int i = 1; i <= 6; i++) {
        int off = w * ((i + 1) / 2) / 9;
        piece(p, 0, edge - i, w, 1, i & 1 ? -off : off, edge - i, NULL);
    }
}

WIPE(0x552e40, Wipe_BlindsRight) { for (int i = 0; i < w; i++) if ((i & 7) <= t >> 5) part(p, i, 0, 1, h); }
WIPE(0x553040, Wipe_BlindsLeft) { for (int i = 0; i < w; i++) if (7 - (i & 7) <= t >> 5) part(p, i, 0, 1, h); }
WIPE(0x553440, Wipe_WideBlindsLeft) { for (int i = 0; i < w; i++) if (15 - (i & 15) <= t >> 4) part(p, i, 0, 1, h); }
WIPE(0x553840, Wipe_BlindsUp) { for (int i = 0; i < h; i++) if (7 - (i & 7) <= t >> 5) part(p, 0, i, w, 1); }
WIPE(0x553c40, Wipe_WideBlindsUp) { for (int i = 0; i < h; i++) if (15 - (i & 15) <= t >> 4) part(p, 0, i, w, 1); }

WIPE(0x5540b0, Wipe_SlantedBlinds)
{
    for (int y = 0; y < h; y++)
        for (int x = -(y % 15); x < w; x += 16) {
            int n = t >> 4;
            if (x + n > w) n = w - x;
            if (x < 0) part(p, 0, y, most(n + x, 0), 1);
            else part(p, x, y, n, 1);
        }
}

/* the three circles: around the middle of the left side, of the right side, and of the bottom's width */
#define CIRCLE(r) \
    int half = (r) >> 1, square = (r) * (r) / 4; \
    for (int k = -half, row = (h >> 1) - half; row < (h >> 1) + half; k++, row++)

WIPE(0x554ff0, Wipe_CircleFromLeft)
{
    int r = TRUNC(2 * sqrtl(h * h / 4 + w * w)) * t >> 8;
    CIRCLE(r) {
        int n = TRUNC(sqrtl(square - k * k)), y = most(row, 0);
        part(p, 0, y, least(n, w), least(1, h - y));
    }
}

WIPE(0x5552a0, Wipe_CircleFromRight)
{
    int r = TRUNC(2 * sqrtl(h * h / 4 + w * w)) * t >> 8;
    CIRCLE(r) {
        int n = TRUNC(sqrtl(square - k * k)), x = most(w - n, 0), y = most(row, 0);
        part(p, x, y, x + n > w ? w - x : n, least(1, h - y));
    }
}

WIPE(0x555570, Wipe_CircleFromMiddle)
{
    int r = (w + h) * t >> 8;
    CIRCLE(r) {
        int n = TRUNC(2 * sqrtl(square - k * k)), x = most((w >> 1) - (n >> 1), 0), y = most(row, 0);
        part(p, x, y, x + n > w ? w - x : n, least(1, h - y));
    }
}

static void dither(const struct wipe *p, int w, int h, int t, int step, uint32_t order)
{
    for (int y = 0; y < h; y += step)
        for (int x = 0; x < w; x += step) {
            int cw = least(step, w - x), ch = least(step, h - y);
            if ((&GAME_VAR(int, order))[((x / step & 3) + y / step * 4) & 15] <= t >> 4) part(p, x, y, cw, ch);
        }
}

WIPE(0x555820, Wipe_Dither1) { dither(p, w, h, t, 1, 0x5ecc9c); }
WIPE(0x555f40, Wipe_Dither2Out) { dither(p, w, h, t, 2, 0x5ecd5c); }
WIPE(0x5561e0, Wipe_Dither4) { dither(p, w, h, t, 4, 0x5ecd9c); }
WIPE(0x556480, Wipe_Dither4Out) { dither(p, w, h, t, 4, 0x5ecddc); }
WIPE(0x5569c0, Wipe_Dither8Out) { dither(p, w, h, t, 8, 0x5ece5c); }

WIPE(0x556c60, Wipe_ShakyRows)
{
    make_cosines(0xa52ecf, 0xa52ece, 0x556f10);
    for (int i = 0; i < h; i++) piece(p, 0, i, w, 1, COS(i) * (0xff - t) * 2 >> 16, i, NULL);
}

/* the ones below push every block away from its place, less and less as t gets on */
#define FOR_BLOCKS(bw, bh) \
    for (int y = 0; y < h; y += (bh)) \
        for (int x = 0; x < w; x += (bw))
#define BLOCK(bw, bh, dx, dy) piece(p, x, y, least(bw, w - x), least(bh, h - y), x + (dx), y + (dy), NULL)
#define FROM_MIDDLE int dx = x - w / 2, dy = y - h / 2, far = distance(dx, dy)
#define REACH ((w + h) - ((w + h) * t >> 8))

WIPE(0x558fb0, Wipe_RippleWide)
{
    const uint8_t *noise = ripple_table();
    int reach = REACH;
    FOR_BLOCKS(4, 2) {
        FROM_MIDDLE;
        if (far) dx = (dx << 8) / far, dy = (dy << 8) / far;
        BLOCK(4, 2, noise[(y / 2 * 0x1a + x) & 255] * dx * reach >> 16, noise[(y / 2 * 0x26 + 1 + x) & 255] * dy * reach >> 16);
    }
}

WIPE(0x5593f0, Wipe_Ripple)
{
    const uint8_t *noise = ripple_table();
    int reach = REACH;
    FOR_BLOCKS(2, 2) {
        FROM_MIDDLE;
        if (far) dx = (dx << 8) / far, dy = (dy << 8) / far;
        BLOCK(2, 2, noise[(y / 2 * 0x1a + x) & 255] * dx * reach >> 16, noise[(y / 2 * 0x26 + 1 + x) & 255] * dy * reach >> 16);
    }
}

WIPE(0x559830, Wipe_TurningRipple)
{
    const uint8_t *noise = ripple_table();
    int reach = REACH, angle = (0x100 - t) * 2, c = COS(angle), s = COS(angle - 0x80);
    FOR_BLOCKS(4, 2) {
        FROM_MIDDLE;
        if (far) dx = (dx << 8) / far, dy = (dy << 8) / far;
        BLOCK(4, 2, (noise[(y / 2 * 0x1a + x) & 255] * dx * reach >> 16) * c >> 16, (noise[(y / 2 * 0x26 + 1 + x) & 255] * dy * reach >> 16) * s >> 16);
    }
}

WIPE(0x559d40, Wipe_Turn)
{
    ripple_table();
    int reach = REACH, angle = (0x100 - t) * 2, c = COS(angle), s = COS(angle - 0x80);
    FOR_BLOCKS(4, 2) {
        FROM_MIDDLE;
        if (far) dx = ((dx << 8) * s >> 16) / far, dy = ((dy << 8) * c >> 16) / far;
        BLOCK(4, 2, dx * reach >> 8, dy * reach >> 8);
    }
}

WIPE(0x55ae70, Wipe_Whirl)
{
    const uint8_t *noise = ripple_table();
    int reach = REACH, angle = (0x100 - t) * 2, c = COS(angle), s = COS(angle - 0x80);
    FOR_BLOCKS(4, 4) {
        FROM_MIDDLE;
        int tx = (c * dx >> 16) - (s * dy >> 16), ty = (c * dy >> 16) + (s * dx >> 16);
        if (far) dx = (dx << 8) / far, dy = (dy << 8) / far;
        BLOCK(4, 4, ((noise[(y / 4 * 0x34 + x) & 255] * dx * reach >> 16) * c >> 16) - dx + tx, ((noise[(y / 4 * 0x4c + 1 + x) & 255] * dy * reach >> 16) * s >> 16) - dy + ty);
    }
}

WIPE(0x55bca0, Wipe_Crumble)
{
    const uint8_t *noise = ripple_table();
    int k = 0x100 - t;
    FOR_BLOCKS(4, 4) {
        int col = x >> 2, row = y >> 2;
        BLOCK(4, 4, (noise[(col + 13 * row) & 255] - 0x80) * k >> 11, noise[(col + 19 * row) & 255] * k >> 11);
    }
}

/* the whole picture at once, then the place it covers is passed on to the surface */
GAME_FN(0x557b00, CDECLCALL, uint32_t, Wipe_WholeAndMark, (uint32_t dst, uint32_t src, int x, int y, int t, uint32_t mode, uint32_t level, struct rect *clip))
{
    struct wipe p = { dst, src, x, y, mode, level, (uint32_t)(uintptr_t)clip };
    int w, h;
    if (t <= 0) return 0;
    if (t >= 0x100 && mode <= 3) return draw(&p, x, y, NULL, NULL);
    CALL_THIS(METHOD(src, 0x38), src, &w, &h);
    draw(&p, x, y, NULL, NULL);
    struct rect all = { x, y, x + w, y + h }, seen;
    if (!clip) return CALL_THIS(METHOD(dst, 0x34), dst, &all);
    CALL_STD(GAME_VAR(uint32_t, 0x5da2f4), &seen, &all, clip);
    return CALL_THIS(METHOD(dst, 0x34), dst, &seen);
}

/* fills the cosine table, once */
GAME_FN(0x55dcf0, THISCALL, uint32_t, Cosines_Init, (uint32_t self))
{
    if (GAME_VAR(uint8_t, 0xa536e8)) return self;
    for (int i = 0; i < 512; i++) COS(i) = TRUNC(cosl(i * 3.141592653589793L * 0.00390625L) * 65536.0L);
    GAME_VAR(uint8_t, 0xa536e8) = 1;
    return self;
}

/* runs wipe number kind. Up to 0x100 the picture comes, from there to 0x200 it goes away again, by the same
 * wipe or the opposite one. Kinds below 0 are objects added while running, in a list of 16-byte entries */
GAME_FN(0x54dc50, CDECLCALL, uint32_t, Wipe_Run,
    (int kind, uint32_t dst, uint32_t src, int x, int y, int t, uint32_t mode, uint32_t level, uint32_t clip))
{
    if (kind < 0) {
        uint32_t list = GAME_VAR(uint32_t, 0xa52edc);
        int count = list ? (int)(GAME_VAR(uint32_t, 0xa52ee0) - list) >> 4 : 0;
        if (-1 - kind >= count) return 1;
        uint32_t own = GAME_VAR(uint32_t, list + (-1 - kind) * 16 + 4);
        return CALL_THIS(METHOD(own, 0), own, dst, src, x, y, t, mode, level, clip);
    }
    if (t > 0x100) {
        t = 0x200 - t;
        switch (kind) {
        case 5: case 7: case 17 ... 21: case 54 ... 60: case 67: case 68: break;
        case 8 ... 11: case 22: case 23: case 26: case 27: case 36 ... 45: kind ^= 1; break;
        case 13 ... 16: kind = 29 - kind; break;
        case 71 ... 78: kind += kind & 1 ? 1 : -1; break;
        default: t = 0;
        }
    }
    if (kind >= 0x53) return 1;
    return CALL_CDECL((&GAME_VAR(uint32_t, 0x5ecb50))[kind], dst, src, x, y, t, mode, level, clip);
}
