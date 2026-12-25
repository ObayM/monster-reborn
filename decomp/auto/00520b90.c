#include "../types/surface.h"

static int32_t Sar16(int32_t a) { return (int32_t)(((uint32_t)a >> 16) | ((a < 0) ? 0xffff0000u : 0u)); }
static int32_t Sar1(int32_t a) { return (int32_t)(((uint32_t)a >> 1) | ((a < 0) ? 0x80000000u : 0u)); }

/* words of the frame holding the size, this and the pivot */
enum { WIDTH = 4, HEIGHT, SCALED_HEIGHT, SELF, RIGHT_OFFSET = 26, SCALED_WIDTH = 29, PIVOT_Y = 31 };

/* draws a sprite rotated by angle about a pivot chosen by mode, scaled by a 16.16 factor;
 * builds the source and rotated destination quads then calls the quad blitter */
GAME_FN(0x520b90, THISCALL, uint32_t, Sprite_DrawRotatedScaled,
        (void *self, uint32_t *source, int32_t x_arg, int32_t y_arg, uint32_t angle,
         int32_t scale_arg, uint32_t mode, int32_t *src_rect, uint32_t extra)) {
    int32_t *slot = (int32_t *)guest_frame();
    /* x, y of each corner, going round from the top left: in the source and where it lands */
    int32_t *corners = (int32_t *)(slot + 16);
    int32_t *turned = (int32_t *)(slot + 8);
    int32_t x = x_arg;
    int32_t y = y_arg;
    int32_t scale = scale_arg;
    int32_t *rect = src_rect;

    slot[SELF] = (int32_t)self;

    if (rect == NULL) {
        uint32_t *vtbl = (uint32_t *)*source;
        rect = (int32_t *)((uint8_t *)source + 0x18);
        CALL_THIS(vtbl[SURFACE_GET_SIZE / 4], source, &slot[WIDTH], &slot[HEIGHT]);
    } else {
        int32_t src_width = rect[2] - rect[0];
        int32_t src_height = rect[3] - rect[1];
        slot[WIDTH] = src_width;
        slot[HEIGHT] = src_height;
    }

    int32_t width = slot[WIDTH];
    int32_t height = slot[HEIGHT];

    if (scale == 0)
        return 0;

    int32_t scaled_width = WIN32(MulDiv, width, scale, 0x10000);
    slot[SCALED_WIDTH] = scaled_width;

    int32_t scaled_height = WIN32(MulDiv, height, scale, 0x10000);
    slot[SCALED_HEIGHT] = scaled_height;

    if (scaled_width == 0 || scaled_height == 0)
        return 0;

    int32_t pivot_x, pivot_y;
    switch (mode) {
    case 0:
        pivot_x = x;
        pivot_y = y;
        slot[PIVOT_Y] = pivot_y;
        break;
    case 1:
        pivot_x = scaled_width + x;
        pivot_y = y;
        slot[PIVOT_Y] = pivot_y;
        break;
    case 2:
        pivot_x = x;
        pivot_y = scaled_height + y;
        slot[PIVOT_Y] = pivot_y;
        break;
    case 3:
        pivot_x = scaled_width + x;
        pivot_y = scaled_height + y;
        slot[PIVOT_Y] = pivot_y;
        break;
    case 4:
        pivot_x = Sar1(scaled_width) + x;
        pivot_y = Sar1(scaled_height) + y;
        slot[PIVOT_Y] = pivot_y;
        break;
    default:
        pivot_x = y;
        pivot_y = (int32_t)src_rect;
        break;
    }

    int32_t left = rect[0];
    int32_t top = rect[1];
    int32_t right = rect[2];
    int32_t bottom = rect[3];
    /* the source quad: top left, top right, bottom right, bottom left */
    corners[0] = left;
    corners[2] = right - 1;
    corners[4] = right - 1;
    corners[6] = left;
    corners[1] = top;
    corners[5] = bottom - 1;
    corners[7] = bottom - 1;
    corners[3] = top;

    /* the table holds cosines; the sine of the angle is the cosine a quarter turn earlier */
    uint32_t sin_index = (angle - 0x80u) & 0x1ffu;
    uint32_t cos_index = angle & 0x1ffu;
    int32_t sine = Math_Cosines[sin_index];
    int32_t cosine = Math_Cosines[cos_index];

    int32_t dx_left = x - pivot_x;
    int32_t dy_top = y - pivot_y;
    int32_t dx_right = scaled_width - pivot_x + x;
    slot[RIGHT_OFFSET] = dx_right;
    int32_t dy_bottom = scaled_height - pivot_y + y;

    /* the destination quad, each corner the pivot offset turned by the angle */
    turned[0] = Sar16(dx_left * cosine - dy_top * sine) + pivot_x;
    turned[1] = Sar16(dy_top * cosine + dx_left * sine) + pivot_y;
    turned[2] = Sar16(dx_right * cosine - dy_top * sine) + pivot_x;
    turned[3] = Sar16(dy_top * cosine + dx_right * sine) + pivot_y;
    turned[4] = Sar16(dx_right * cosine - dy_bottom * sine) + pivot_x;
    turned[5] = Sar16(dy_bottom * cosine + dx_right * sine) + pivot_y;
    turned[6] = Sar16(dx_left * cosine - dy_bottom * sine) + pivot_x;
    turned[7] = Sar16(dy_bottom * cosine + dx_left * sine) + pivot_y;

    return CALL(Surface_BlitQuad, self, source, corners, turned, extra, 0, 4);
}
