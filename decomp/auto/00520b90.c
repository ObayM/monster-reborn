#include "../decomp.h"

/* fixed-point helpers the compiler wrote out for the 32-bit arithmetic */
static int32_t Mul32(int32_t a, int32_t b) { return (int32_t)((uint32_t)a * (uint32_t)b); }
static int32_t Add32(int32_t a, int32_t b) { return (int32_t)((uint32_t)a + (uint32_t)b); }
static int32_t Sub32(int32_t a, int32_t b) { return (int32_t)((uint32_t)a - (uint32_t)b); }
static int32_t Sar16(int32_t a) { return (int32_t)(((uint32_t)a >> 16) | ((a < 0) ? 0xffff0000u : 0u)); }
static int32_t Sar1(int32_t a) { return (int32_t)(((uint32_t)a >> 1) | ((a < 0) ? 0x80000000u : 0u)); }

/* draws a sprite rotated by angle about a pivot chosen by mode, scaled by a 16.16 factor;
 * builds the source and rotated destination quads then calls the quad blitter */
GAME_FN(0x520b90, THISCALL, uint32_t, Sprite_DrawRotatedScaled,
        (void *self, uint32_t *obj, int32_t x_in, int32_t y_in, uint32_t angle,
         int32_t scale_in, uint32_t mode, int32_t *rect_in, uint32_t extra))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t x = x_in;
    int32_t y = y_in;
    int32_t scale = scale_in;
    int32_t *rect = rect_in;

    *(uint32_t *)(frame + 0x1c) = (uint32_t)(uintptr_t)self;

    if (rect == NULL) {
        uint32_t *vtbl = (uint32_t *)*obj;
        rect = (int32_t *)((uint8_t *)obj + 0x18);
        CALL_THIS(vtbl[0x38 / 4], obj, (void *)(frame + 0x10), (void *)(frame + 0x14));
    } else {
        int32_t src_w = Sub32(rect[2], rect[0]);
        int32_t src_h = Sub32(rect[3], rect[1]);
        *(int32_t *)(frame + 0x10) = src_w;
        *(int32_t *)(frame + 0x14) = src_h;
    }

    int32_t width = *(int32_t *)(frame + 0x10);
    int32_t height = *(int32_t *)(frame + 0x14);

    if (scale == 0) return 0;

    int32_t scaled_width = (int32_t)WIN32(MulDiv, width, scale, 0x10000);
    *(int32_t *)(frame + 0x74) = scaled_width;

    int32_t scaled_height = (int32_t)WIN32(MulDiv, height, scale, 0x10000);
    *(int32_t *)(frame + 0x18) = scaled_height;

    if (scaled_width == 0 || scaled_height == 0) return 0;

    int32_t pivot_x, pivot_y;
    switch (mode) {
    case 0:
        pivot_x = x;
        pivot_y = y;
        *(int32_t *)(frame + 0x7c) = pivot_y;
        break;
    case 1:
        pivot_x = Add32(scaled_width, x);
        pivot_y = y;
        *(int32_t *)(frame + 0x7c) = pivot_y;
        break;
    case 2:
        pivot_x = x;
        pivot_y = Add32(scaled_height, y);
        *(int32_t *)(frame + 0x7c) = pivot_y;
        break;
    case 3:
        pivot_x = Add32(scaled_width, x);
        pivot_y = Add32(scaled_height, y);
        *(int32_t *)(frame + 0x7c) = pivot_y;
        break;
    case 4:
        pivot_x = Add32(Sar1(scaled_width), x);
        pivot_y = Add32(Sar1(scaled_height), y);
        *(int32_t *)(frame + 0x7c) = pivot_y;
        break;
    default:
        pivot_x = y;
        pivot_y = (int32_t)(uintptr_t)rect_in;
        break;
    }

    int32_t left = rect[0];
    int32_t top = rect[1];
    int32_t right = rect[2];
    int32_t bottom = rect[3];
    /* the source quad: top left, top right, bottom right, bottom left */
    *(int32_t *)(frame + 0x40) = left;
    *(int32_t *)(frame + 0x48) = Sub32(right, 1);
    *(int32_t *)(frame + 0x50) = Sub32(right, 1);
    *(int32_t *)(frame + 0x58) = left;
    *(int32_t *)(frame + 0x44) = top;
    *(int32_t *)(frame + 0x54) = Sub32(bottom, 1);
    *(int32_t *)(frame + 0x5c) = Sub32(bottom, 1);
    *(int32_t *)(frame + 0x4c) = top;

    /* the table holds cosines; the sine of the angle is the cosine a quarter turn earlier */
    uint32_t sin_index = (angle - 0x80u) & 0x1ffu;
    uint32_t cos_index = angle & 0x1ffu;
    int32_t sine = Math_Cosines[sin_index];
    int32_t cosine = Math_Cosines[cos_index];

    int32_t dx_left = Sub32(x, pivot_x);
    int32_t dy_top = Sub32(y, pivot_y);
    int32_t dx_right = Add32(Sub32(scaled_width, pivot_x), x);
    *(int32_t *)(frame + 0x68) = dx_right;
    int32_t dy_bottom = Add32(Sub32(scaled_height, pivot_y), y);

    /* the destination quad, each corner the pivot offset turned by the angle */
    *(int32_t *)(frame + 0x20) = Add32(Sar16(Sub32(Mul32(dx_left, cosine), Mul32(dy_top, sine))), pivot_x);
    *(int32_t *)(frame + 0x24) = Add32(Sar16(Add32(Mul32(dy_top, cosine), Mul32(dx_left, sine))), pivot_y);
    *(int32_t *)(frame + 0x28) = Add32(Sar16(Sub32(Mul32(dx_right, cosine), Mul32(dy_top, sine))), pivot_x);
    *(int32_t *)(frame + 0x2c) = Add32(Sar16(Add32(Mul32(dy_top, cosine), Mul32(dx_right, sine))), pivot_y);
    *(int32_t *)(frame + 0x30) = Add32(Sar16(Sub32(Mul32(dx_right, cosine), Mul32(dy_bottom, sine))), pivot_x);
    *(int32_t *)(frame + 0x34) = Add32(Sar16(Add32(Mul32(dy_bottom, cosine), Mul32(dx_right, sine))), pivot_y);
    *(int32_t *)(frame + 0x38) = Add32(Sar16(Sub32(Mul32(dx_left, cosine), Mul32(dy_bottom, sine))), pivot_x);
    *(int32_t *)(frame + 0x3c) = Add32(Sar16(Add32(Mul32(dy_bottom, cosine), Mul32(dx_left, sine))), pivot_y);

    return CALL(Surface_BlitQuad, self, obj, (void *)(frame + 0x40), (void *)(frame + 0x20), extra, 0, 4);
}
