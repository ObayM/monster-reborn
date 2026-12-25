/* Rotated, scaled and blended sprite drawing */
#include "../pictures.h"
#include "../types/surface.h"

/* Builds the source and rotated destination quads for an object of size w x h (rotation 0x5a/0xb4/0x10e/other,
 * optional 16.16 scale) and passes them to Surface_BlitQuad */
GAME_FN(0x4226c0, CDECLCALL, uint32_t, Sprite_DrawRotated, (uint32_t self, uint32_t obj, int32_t x, int32_t y, int32_t rot, int32_t scale)) {
    uint32_t surface = obj;
    int32_t width;
    int32_t *height_out = (int32_t *)&obj;   /* SURFACE_GET_SIZE writes the height back into the argument slot */

    VCALL(surface, SURFACE_GET_SIZE, &width, height_out);

    int32_t src_width = width;
    int32_t src_height = *height_out;

    int32_t source[8];
    int32_t dest[8];

    source[0] = 0;
    source[1] = 0;
    source[2] = src_width - 1;
    source[3] = 0;
    source[4] = src_width - 1;
    source[5] = src_height - 1;
    source[6] = 0;
    source[7] = src_height - 1;

    int32_t w = src_width;
    int32_t h = src_height;
    if (scale != 0) {
        w = (int32_t)WIN32(MulDiv, src_width, scale, 0x10000);
        h = (int32_t)WIN32(MulDiv, src_height, scale, 0x10000);
        *height_out = h;
    }

    if (rot == 0x5a) {
        int32_t right = h + x - 1;
        int32_t bottom = w + y - 1;
        dest[1] = y;
        dest[4] = x;
        dest[6] = x;
        dest[0] = right;
        dest[2] = right;
        dest[7] = y;
        dest[3] = bottom;
        dest[5] = bottom;
    } else if (rot == 0xb4) {
        int32_t right = w + x - 1;
        int32_t bottom = h + y - 1;
        dest[2] = x;
        dest[4] = x;
        dest[0] = right;
        dest[1] = bottom;
        dest[3] = bottom;
        dest[5] = y;
        dest[6] = right;
        dest[7] = y;
    } else if (rot == 0x10e) {
        int32_t bottom = w + y - 1;
        int32_t right = h + x - 1;
        dest[0] = x;
        dest[1] = bottom;
        dest[2] = x;
        dest[3] = y;
        dest[4] = right;
        dest[5] = y;
        dest[6] = right;
        dest[7] = bottom;
    } else {
        int32_t right = w + x - 1;
        int32_t bottom = h + y - 1;
        dest[0] = x;
        dest[1] = y;
        dest[2] = right;
        dest[3] = y;
        dest[4] = right;
        dest[5] = bottom;
        dest[6] = x;
        dest[7] = bottom;
    }

    return CALL(Surface_BlitQuad, self, surface, source, dest, 0, 0, 4);
}

/* rounds a 16.16 fixed point product down to a whole number (arithmetic shift) */
static int32_t Asr16(uint32_t value)
{
    return (value & 0x80000000u) ? (int32_t)((value >> 16) | 0xffff0000u) : (int32_t)(value >> 16);
}

/* a corner (px, py) of the quad turned by the sprite's angle; the cosine table holds the sine 90 degrees further on */
static int32_t RotatedX(int32_t px, int32_t cs, int32_t py, int32_t sn)
{
    uint32_t product = (uint32_t)px * (uint32_t)cs - (uint32_t)py * (uint32_t)sn;
    return Asr16(product);
}

static int32_t RotatedY(int32_t py, int32_t cs, int32_t px, int32_t sn)
{
    uint32_t product = (uint32_t)py * (uint32_t)cs + (uint32_t)px * (uint32_t)sn;
    return Asr16(product);
}

typedef struct SpriteFrame {
    uint8_t unknown_00[0x10];
    int32_t width;              /* 0x10  the surface reports its picture size here */
    int32_t height;             /* 0x14 */
    int32_t quad[4][2];         /* 0x18  the corners on screen */
    int32_t picture[4][2];      /* 0x38  the same corners in the picture */
    uint8_t unknown_58[0x18];
    int32_t draw_height;        /* 0x70 */
} SpriteFrame;

/* the frame and the surface are read and written here in exactly the written order */
static int32_t Read32(const void *slot)
{
    return *(const volatile int32_t *)slot;
}

static void Write32(void *slot, int32_t value)
{
    *(volatile int32_t *)slot = value;
}

/* turns the corner (px, py) and moves it to the sprite's centre */
static void PutCorner(int32_t point[2], int32_t px, int32_t py, int32_t cs, int32_t sn, int32_t x, int32_t y)
{
    Write32(&point[0], (int32_t)((uint32_t)RotatedX(px, cs, py, sn) + (uint32_t)x));
    Write32(&point[1], (int32_t)((uint32_t)RotatedY(py, cs, px, sn) + (uint32_t)y));
}

/* draws a rotated, scaled sprite and submits the resulting quad to Surface_DrawPolygon */
GAME_FN(0x422840, CDECLCALL, uint32_t, Sprite_DrawRotScaled, (uint32_t ctx, Surface *surface, int32_t x, int32_t y, uint32_t angle, int32_t scale_x, int32_t scale_y, uint32_t extra)) {
    SpriteFrame *locals = (SpriteFrame *)guest_frame();

    /* the surface reports its picture width and height into the frame */
    uint32_t vtable = *(volatile uint32_t *)surface;
    uint32_t get_size = *(volatile uint32_t *)(vtable + SURFACE_GET_SIZE);
    CALL_THIS(get_size, surface, &locals->width, &locals->height);

    if (scale_x == 0 || scale_y == 0)
        return 0;

    uint32_t muldiv = IMPORT(MulDiv);
    int32_t draw_w = (int32_t)CALL_STD(muldiv, (uint32_t)Read32(&locals->width) - 1u, (uint32_t)scale_x, 0x10000u);
    int32_t draw_h = (int32_t)CALL_STD(muldiv, (uint32_t)Read32(&locals->height) - 1u, (uint32_t)scale_y, 0x10000u);
    Write32(&locals->draw_height, draw_h);

    if (draw_w == 0 || draw_h == 0)
        return 0;

    /* the part of the picture to draw, without its last pixel and last row */
    int32_t tex_left = Read32(&surface->clip_left);
    int32_t tex_right = Read32(&surface->clip_right);
    int32_t tex_top = Read32(&surface->clip_top);
    int32_t tex_bottom = Read32(&surface->clip_bottom);

    Write32(&locals->picture[0][0], tex_left);
    Write32(&locals->picture[3][0], tex_left);

    int32_t tex_right_last = tex_right - 1;
    Write32(&locals->picture[1][0], tex_right_last);
    Write32(&locals->picture[2][0], tex_right_last);

    int32_t cs = Math_Cosines[angle & 0x1ff];
    Write32(&locals->picture[0][1], tex_top);

    int32_t sn = Math_Cosines[(angle - 0x80) & 0x1ff];
    Write32(&locals->picture[1][1], tex_top);

    int32_t tex_bottom_last = tex_bottom - 1;
    Write32(&locals->picture[2][1], tex_bottom_last);
    Write32(&locals->picture[3][1], tex_bottom_last);

    /* corner offsets from the sprite centre; one side rounds up so the quad covers every pixel */
    int32_t half_w = draw_w / 2;
    int32_t half_h = draw_h / 2;
    int32_t left = -half_w;
    int32_t top = -half_h;
    int32_t right = (draw_w + 1) / 2;
    int32_t bottom = (draw_h + 1) / 2;

    PutCorner(locals->quad[0], left, top, cs, sn, x, y);
    PutCorner(locals->quad[1], right, top, cs, sn, x, y);
    PutCorner(locals->quad[2], right, bottom, cs, sn, x, y);
    PutCorner(locals->quad[3], left, bottom, cs, sn, x, y);

    return CALL(Surface_DrawPolygon, ctx, surface, locals->picture, locals->quad, extra, 0u, 4u);
}

/* draws a rotated, scaled quad: builds dest/src quads and calls the blit routine at Surface_BlitQuad */
GAME_FN(0x422a20, CDECLCALL, uint32_t, Surface_DrawRotated,
        (void *target, Surface *surface, int32_t x, int32_t y, uint32_t angle, int32_t scale_x, int32_t scale_y, uint32_t alpha)) {
    int32_t size[2] = {0, 0};
    VCALL(surface, SURFACE_GET_SIZE, size, &size[1]);
    if (scale_x == 0 || scale_y == 0) {
        return 0;
    }

    int32_t width = (int32_t)WIN32(MulDiv, size[0] - 1, scale_x, 0x10000);
    int32_t height = (int32_t)WIN32(MulDiv, size[1] - 1, scale_y, 0x10000);
    *(int32_t *)((uint8_t *)guest_frame() + 0x70) = height;
    if (width == 0 || height == 0) {
        return 0;
    }

    int32_t left = surface->clip_left;
    int32_t top = surface->clip_top;
    int32_t right = surface->clip_right;
    int32_t bottom = surface->clip_bottom;
    int32_t src[8] = {
        left, top,
        right - 1, top,
        right - 1, bottom - 1,
        left, bottom - 1,
    };

    int32_t c = Math_Cosines[angle & 0x1ff];
    int32_t s = Math_Cosines[(angle - 0x80) & 0x1ff];
    int32_t nx = -(width / 2);
    int32_t ny = -(height / 2);
    int32_t px = (width + 1) / 2;
    int32_t py = (height + 1) / 2;

#define MUL(p, q) ((uint32_t)(p) * (uint32_t)(q))
    int32_t dst[8];
    dst[0] = ((int32_t)(MUL(nx, c) - MUL(ny, s)) >> 16) + x;
    dst[1] = ((int32_t)(MUL(ny, c) + MUL(nx, s)) >> 16) + y;
    dst[2] = ((int32_t)(MUL(px, c) - MUL(ny, s)) >> 16) + x;
    dst[3] = ((int32_t)(MUL(ny, c) + MUL(px, s)) >> 16) + y;
    dst[4] = ((int32_t)(MUL(px, c) - MUL(py, s)) >> 16) + x;
    dst[5] = ((int32_t)(MUL(py, c) + MUL(px, s)) >> 16) + y;
    dst[6] = ((int32_t)(MUL(nx, c) - MUL(py, s)) >> 16) + x;
    dst[7] = ((int32_t)(MUL(py, c) + MUL(nx, s)) >> 16) + y;
#undef MUL

    return CALL(Surface_BlitQuad, target, surface, src, dst, alpha, 0, 4);
}

/* draws a rotated, scaled sprite via a temporary rotated quad */
static int32_t mul_lo(int32_t a, int32_t b) { return (int32_t)((uint32_t)a * (uint32_t)b); }

static int32_t add_lo(int32_t a, int32_t b) { return (int32_t)((uint32_t)a + (uint32_t)b); }

static int32_t sub_lo(int32_t a, int32_t b) { return (int32_t)((uint32_t)a - (uint32_t)b); }

static int32_t sar16_i32(int32_t v) {
    uint32_t u = (uint32_t)v;
    if (v < 0) return (int32_t)((u >> 16) | 0xffff0000u);
    return (int32_t)(u >> 16);
}

GAME_FN(0x422c00, CDECLCALL, uint32_t, Sprite_DrawBlendedRotated,
        (uint32_t ctx, uint32_t *obj, int32_t x, int32_t y, uint32_t angle,
         int32_t scale_x, int32_t scale_y, int32_t alpha))
{
    uint8_t *frame;
    int32_t *size, *src, *dst;
    int32_t width, height, cs, sn, hx0, hy0, hx1, hy1;
    int32_t left, top, right, bottom;

    if (alpha >= 0x100) {
        return CALL(Sprite_DrawRotScaled, ctx, obj, x, y, angle, scale_x, scale_y, 0);
    }

    frame = (uint8_t *)guest_frame();
    size = (int32_t *)(frame + 0x10);
    dst = (int32_t *)(frame + 0x18);
    src = (int32_t *)(frame + 0x38);

    VCALL(obj, SURFACE_GET_SIZE, size, &size[1]);
    if (scale_x == 0 || scale_y == 0) {
        return 0;
    }

    width = (int32_t)WIN32(MulDiv, (int32_t)((uint32_t)size[0] - 1u), scale_x, 0x10000);
    height = (int32_t)WIN32(MulDiv, (int32_t)((uint32_t)size[1] - 1u), scale_y, 0x10000);
    *(volatile int32_t *)(frame + 0x70) = height;
    if (width == 0 || height == 0) {
        return 0;
    }

    left = FIELD(int32_t, obj, 0x18);
    top = FIELD(int32_t, obj, 0x1c);
    right = FIELD(int32_t, obj, 0x20);
    bottom = FIELD(int32_t, obj, 0x24);

    src[0] = left;
    src[1] = top;
    src[3] = top;
    src[6] = left;
    src[5] = (int32_t)((uint32_t)bottom - 1u);
    src[7] = src[5];
    src[2] = (int32_t)((uint32_t)right - 1u);
    src[4] = src[2];

    cs = Math_Cosines[angle & 0x1ffu];
    sn = Math_Cosines[(angle - 0x80u) & 0x1ffu];

    hx0 = -(width / 2);
    hy0 = -(height / 2);
    hx1 = (int32_t)((uint32_t)width + 1u) / 2;
    hy1 = (int32_t)((uint32_t)height + 1u) / 2;

    dst[0] = add_lo(sar16_i32(sub_lo(mul_lo(hx0, cs), mul_lo(hy0, sn))), x);
    dst[1] = add_lo(sar16_i32(add_lo(mul_lo(hy0, cs), mul_lo(hx0, sn))), y);
    dst[2] = add_lo(sar16_i32(sub_lo(mul_lo(hx1, cs), mul_lo(hy0, sn))), x);
    dst[3] = add_lo(sar16_i32(add_lo(mul_lo(hy0, cs), mul_lo(hx1, sn))), y);
    dst[4] = add_lo(sar16_i32(sub_lo(mul_lo(hx1, cs), mul_lo(hy1, sn))), x);
    dst[5] = add_lo(sar16_i32(add_lo(mul_lo(hy1, cs), mul_lo(hx1, sn))), y);
    dst[7] = add_lo(sar16_i32(add_lo(mul_lo(hy1, cs), mul_lo(hx0, sn))), y);
    dst[6] = add_lo(sar16_i32(sub_lo(mul_lo(hx0, cs), mul_lo(hy1, sn))), x);

    return CALL(Surface_MixPolygon, ctx, obj, (uint32_t)alpha & 0xffu, src, dst, 0, 0, 4);
}

static int32_t Abs32(uint32_t v) {
    uint32_t sign = 0u - (v >> 31);
    return (int32_t)((v ^ sign) - sign);
}

/* draws a thick line by stepping a Bresenham line and painting horizontal one-pixel-high rects */
GAME_FN(0x424ca0, CDECLCALL, uint32_t, Surface_DrawThickLine,
    (Surface *surface, uint32_t dest, const int32_t *start, const int32_t *end, int32_t thickness))
{
    uint32_t rect[4];
    int32_t x0 = start[0];
    int32_t y0 = start[1];
    int32_t x1 = end[0];
    int32_t y1 = end[1];
    int32_t dx = x1 - x0;
    int32_t dy = y1 - y0;
    int32_t absdx = Abs32(dx);
    int32_t absdy = Abs32(dy);
    int32_t step = (x0 < x1 && y0 < y1) ? 1 : -1;

    if (absdx > absdy) {
        int32_t lastX = x1;
        if (x0 > x1) {
            if (y0 > y1)
                step = 1;
            lastX = x0;
            x0 = x1;
            y0 = y1;
        }

        int32_t err = absdx / 2;
        if (x0 > lastX)
            return 0;

        int32_t half = thickness / 2;
        int32_t right = x0 + half;
        int32_t bottom = y0 + 1;
        do {
            WIN32(SetRect, rect, x0 - half, y0, right, bottom);
            VCALL(surface, SURFACE_DRAW, dest, 0, 0, 0, 0, rect);

            err -= absdy;
            if (err < 0) {
                err += absdx;
                y0 += step;
                bottom += step;
            }
            x0++;
            right++;
        } while (x0 <= lastX);
        return 0;
    } else {
        int32_t lastY = y1;
        if (y0 > y1) {
            if (x0 > x1)
                step = 1;
            lastY = y0;
            y0 = y1;
            x0 = x1;
        }

        int32_t err = absdy / 2;
        if (y0 > lastY)
            return 0;

        int32_t half = thickness / 2;
        int32_t right = x0 + half;
        int32_t bottom = y0 + 1;
        do {
            WIN32(SetRect, rect, x0 - half, y0, right, bottom);
            VCALL(surface, SURFACE_DRAW, dest, 0, 0, 0, 0, rect);

            err -= absdx;
            if (err < 0) {
                err += absdy;
                x0 += step;
                right += step;
            }
            y0++;
            bottom++;
        } while (y0 <= lastY);
        return 0;
    }
}
