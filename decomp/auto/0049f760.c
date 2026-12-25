#include "../decomp.h"

/* one side of the shape, going down: where it is and where in the texture, all times 2^20, and the steps per line */
typedef struct { int x, dx, u, du, v, dv; } Edge_49f760;

/* v << 20 divided by the lines it takes, with the original's high half (only the sign of v) */
static inline int per_line_49f760(int v, int lines)
{
    int64_t big = (uint64_t)(uint32_t)(v >> 31) << 32 | (uint32_t)((uint32_t)v << 20);
    return (int)(int64_t)((x87)big / lines);
}

static void scale_49f760(Edge_49f760 *e, int lines)
{
    if (!lines) return;
    e->du = per_line_49f760(e->du, lines);
    e->dv = per_line_49f760(e->dv, lines);
    e->u <<= 20;
    e->v <<= 20;
    e->dx = per_line_49f760(e->dx, lines);
}

static void turn_49f760(Edge_49f760 *e, int lines, Edge_49f760 to)
{
    if (!lines) return;
    to.x = e->x;
    *e = to;
    scale_49f760(e, lines);
}

/* draws a four-cornered piece of a picture, stretched to the corners given, line by line */
GAME_FN(0x49f760, THISCALL, uint32_t, Canvas_DrawQuad, (uint8_t *self, uint8_t *src, int *uv, int *at, int *clip, uint32_t exact))
{
    if (!clip) clip = (int *)(self + 0xc);
    struct { int i, x, y; } c[4];
    for (int i = 0; i < 4; i++) {
        c[i].i = i;
        c[i].x = at[i * 2];
        c[i].y = at[i * 2 + 1];
    }
    CALL(Qsort_Sort, c, 4, 12, AT_CmpRec_Compare);
    int first = c[0].i, x0 = c[0].x, y0 = c[0].y, y1 = c[1].y, y2 = c[2].y;
    int dy1 = y1 - y0, dy2 = y2 - y1, dy3 = c[3].y - y2;

    /* the two corners next to the top one, and the one across */
    int a = GAME_VAR(int, ADDR(Canvas_QuadCornerA) + first * 12), b = GAME_VAR(int, ADDR(Canvas_QuadCornerB) + first * 12), d = GAME_VAR(int, ADDR(Canvas_QuadCornerD) + first * 12);
    int turn = (at[a * 2 + 1] - at[first * 2 + 1]) * (at[b * 2] - at[first * 2])
             - (at[b * 2 + 1] - at[first * 2 + 1]) * (at[a * 2] - at[first * 2]);
    int l = turn < 0 ? b : a, r = turn < 0 ? a : b;

    int u0 = uv[first * 2], v0 = uv[first * 2 + 1];
    int ul = uv[l * 2], vl = uv[l * 2 + 1], ur = uv[r * 2], vr = uv[r * 2 + 1];
    Edge_49f760 left = { x0, x0 - at[l * 2], u0, u0 - ul, v0, v0 - vl };
    Edge_49f760 right = { x0, x0 - at[r * 2], u0, u0 - ur, v0, v0 - vr };
    int lines_left = at[l * 2 + 1] - y0, lines_right = at[r * 2 + 1] - y0;

    int mid = c[1].i;
    if (mid != l && mid != r) return 0;
    int xd = at[d * 2], yd = at[d * 2 + 1], ud = uv[d * 2], vd = uv[d * 2 + 1];
    int left2 = 0, right2 = 0, left3 = 0, right3 = 0;
    Edge_49f760 to2, to3;
    if (mid == l) {
        left2 = yd - y1;
        to2 = (Edge_49f760){ 0, c[1].x - xd, ul, ul - ud, vl, vl - vd };
        if (c[2].i == r) {
            right3 = yd - y2;
            to3 = (Edge_49f760){ 0, c[2].x - xd, ur, ur - ud, vr, vr - vd };
        } else {
            left3 = at[r * 2 + 1] - y2;
            to3 = (Edge_49f760){ 0, c[2].x - at[r * 2], ud, ud - ur, vd, vd - vr };
        }
    } else {
        right2 = yd - y1;
        to2 = (Edge_49f760){ 0, c[1].x - xd, ur, ur - ud, vr, vr - vd };
        if (c[2].i == l) {
            left3 = yd - y2;
            to3 = (Edge_49f760){ 0, c[2].x - xd, ul, ul - ud, vl, vl - vd };
        } else {
            right3 = at[l * 2 + 1] - y2;
            to3 = (Edge_49f760){ 0, c[2].x - at[l * 2], ud, ud - ul, vd, vd - vl };
        }
    }

    uint8_t *image = FIELD(uint8_t *, src, 8);
    int pitch = FIELD(int, self, 0x28);
    uint32_t bits = FIELD(uint32_t, self, 8);
    uint32_t **rows = FIELD(uint32_t **, image, 0x20);
    uint32_t top = clip[1] * pitch + bits, bottom = clip[3] * pitch + bits, row = (y0 - 1) * pitch + bits;
    uint32_t from = row + clip[0] * 4, to = row + clip[2] * 4;
    uint32_t umin = FIELD(uint32_t, image, 0xc), vmin = FIELD(uint32_t, image, 0x10);
    uint32_t umax = FIELD(uint32_t, image, 0x14), vmax = FIELD(uint32_t, image, 0x18);
    int less = (uint8_t)exact ? 0 : 0x100000;

    if (!dy1) right.x -= right.dx;
    left.x <<= 20;
    right.x <<= 20;
    scale_49f760(&left, lines_left);
    scale_49f760(&right, lines_right);

    int du = 0, dv = 0;
    for (int band = 0; band < 3; band++) {
        int lines = band == 0 ? dy1 : band == 1 ? dy2 : dy3;
        if (band == 1) {
            turn_49f760(&left, left2, to2);
            turn_49f760(&right, right2, to2);
        } else if (band == 2) {
            if (!lines) break;
            turn_49f760(&left, left3, to3);
            turn_49f760(&right, right3, to3);
        }
        if (!lines) continue;
        do {
            left.u -= left.du;
            left.v -= left.dv;
            right.u -= right.du;
            right.v -= right.dv;
            row += pitch;
            from += pitch;
            to += pitch;
            left.x -= left.dx;
            right.x -= right.dx;
            int start = left.x & 0xfff00000, width = (right.x & 0xfff00000) - start, n = width >> 20;
            if (width < 0 || !n || row < top || row >= bottom) continue;
            uint32_t p = row + (start >> 18);
            if (n > 1) {
                du = (int)(int64_t)((x87)(left.u - right.u) * 0x100000 / (width - less));
                dv = (int)(int64_t)((x87)(left.v - right.v) * 0x100000 / (width - less));
            }
            uint32_t end = p + n * 4;
            if (end > to) {
                uint32_t cut = (int)(end - to) >> 2;
                if ((uint32_t)n <= cut) continue;
                n -= cut;
            }
            int u = left.u, v = left.v;
            for (; n && p < from; n--, p += 4) {
                u -= du;
                v -= dv;
            }
            for (; n; n--, p += 4) {
                uint32_t tu = u >> 20, tv = v >> 20;
                if (tu >= umin && tv >= vmin && tu < umax && tv < vmax) *(uint32_t *)p = rows[tv][tu];
                u -= du;
                v -= dv;
            }
        } while (--lines);
    }
    return 0;
}
