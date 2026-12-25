#include "../types/surface.h"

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

    cs = ((const int32_t *)0xa52ee8)[angle & 0x1ffu];
    sn = ((const int32_t *)0xa52ee8)[(angle - 0x80u) & 0x1ffu];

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
