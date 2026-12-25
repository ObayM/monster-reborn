/* Rotated and scaled quads */
#include "../types/surface.h"

/* calls the method at Cosines_Init on the global object at Polygon_Cosines */
GAME_FN(0x51ebc0, CDECLCALL, uint32_t, Polygon_InitCosines, (void)) {
    return CALL(Cosines_Init, (void *)ADDR(Polygon_Cosines));
}

static uint32_t CallCdecl10(uint32_t fn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
                            uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9,
                            uint32_t a10) {
    return CALL_CDECL(fn, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);
}

/* both surfaces in the same format: the quads and the blit blocks at +0xc */
static uint32_t CallBlend(uint32_t fn, uint8_t *self, uint8_t *other,
                          uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    return CallCdecl10(fn, a6, (uint32_t)(other + 0xc), a6, (uint32_t)(self + 0xc), a6,
                       a2, a3, a4, a5, a6);
}

/* target format with alpha: the first argument gets the pointer's top byte packed in */
static uint32_t CallBlendPacked(uint32_t fn, uint8_t *self, uint8_t *other,
                                uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    uint32_t block = (uint32_t)(other + 0xc);
    uint32_t first = (block & 0xff000000) | (a6 & 0x00ffffff);
    return CallCdecl10(fn, first, block, a6, (uint32_t)(self + 0xc), a6, a2, a3, a4, a5, a6);
}

/* 24-bit source, 32-bit target: both the first and the third argument get packed */
static uint32_t CallBlendPacked2(uint32_t fn, uint8_t *self, uint8_t *other,
                                 uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    uint32_t block = (uint32_t)(other + 0xc);
    uint32_t first = (block & 0xff000000) | (a6 & 0x00ffffff);
    uint32_t third = (a2 & 0xff000000) | (a6 & 0x00ffffff);
    return CallCdecl10(fn, first, block, third, (uint32_t)(self + 0xc), a6, a2, a3, a4, a5, a6);
}

/* picks the blend routine for the two surfaces' pixel formats and runs it over both quads */
GAME_FN(0x5203c0, THISCALL, uint32_t, Surface_BlitQuad,
        (uint8_t *self, uint8_t *other, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6))
{
    uint32_t formatA, formatB, fn;
    int packed;

    if (CALL(Surface_Lock, self) != 0) {
        return 1;
    }
    if (CALL(Surface_Lock, other) != 0) {
        CALL(Surface_Unlock, self);
        return 1;
    }

    formatA = *(uint32_t *)(self + 0x74);
    formatB = *(uint32_t *)(other + 0x74);

    if (formatA == formatB) {
        switch (formatA) {
        case PIXELS_565:
        case PIXELS_555:
            CallBlend(AT_Poly_0x53cd70, self, other, a2, a3, a4, a5, a6);
            break;
        case PIXELS_RGB24:
            CallBlendPacked2(AT_Poly_0x53da20, self, other, a2, a3, a4, a5, a6);
            break;
        case PIXELS_BGR24:
            CallBlend(AT_Poly_0x53e6c0, self, other, a2, a3, a4, a5, a6);
            break;
        case PIXELS_RGB32:
        case PIXELS_BGR32:
        case PIXELS_RGBA32:
        case PIXELS_BGRA32:
            CallBlend(AT_Poly_0x53f360, self, other, a2, a3, a4, a5, a6);
            break;
        case PIXELS_ALPHA565:
        case PIXELS_ALPHA555:
            CallBlend(AT_Poly_0x540010, self, other, a2, a3, a4, a5, a6);
            break;
        default:
            break;
        }
        CALL(Surface_Unlock, other);
        CALL(Surface_Unlock, self);
        return 0;
    }

    fn = 0;
    packed = 0;

    if (formatA == PIXELS_565) {
        if (formatB == PIXELS_ALPHA565) fn = AT_Poly_0x530ee0;
    } else if (formatA == PIXELS_555) {
        if (formatB == PIXELS_ALPHA555) fn = AT_Poly_0x531ba0;
    } else if (formatA == PIXELS_RGB24) {
        if (formatB == PIXELS_RGBA32) fn = AT_Poly_0x532860;
    } else if (formatA == PIXELS_BGR24) {
        if (formatB == PIXELS_BGRA32) fn = AT_Poly_0x5334f0;
    } else if (formatA == PIXELS_RGB32) {
        if (formatB == PIXELS_RGBA32) fn = AT_Poly_0x534180;
    } else if (formatA == PIXELS_BGR32) {
        if (formatB == PIXELS_BGRA32) fn = AT_Poly_0x534e40;
    }

    if (fn == 0) {
        if (formatB == PIXELS_565) {
            if (formatA == PIXELS_ALPHA565) fn = AT_Poly_0x535b00;
        } else if (formatB == PIXELS_555) {
            if (formatA == PIXELS_ALPHA555) fn = AT_Poly_0x535b00;
        }
    }

    if (fn == 0) {
        if (formatA == PIXELS_RGBA32) {
            if (formatB == PIXELS_RGB24) fn = AT_Poly_0x5367b0;
            else if (formatB == PIXELS_BGR24) fn = AT_Poly_0x537460;
            else if (formatB == PIXELS_RGB32) fn = AT_Poly_0x538110;
            else if (formatB == PIXELS_BGR32) fn = AT_Poly_0x538dd0;
        } else if (formatA == PIXELS_BGRA32) {
            if (formatB == PIXELS_RGB24) {
                fn = AT_Poly_0x539a90;
                packed = 1;
            } else if (formatB == PIXELS_BGR24) {
                fn = AT_Poly_0x53a740;
                packed = 1;
            } else if (formatB == PIXELS_RGB32) {
                fn = AT_Poly_0x53b3f0;
            } else if (formatB == PIXELS_BGR32) {
                fn = AT_Poly_0x53c0b0;
            }
        }
    }

    if (fn == 0) {
        CALL(Surface_Unlock, other);
        CALL(Surface_Unlock, self);
        return 2;
    }

    if (packed) {
        CallBlendPacked(fn, self, other, a2, a3, a4, a5, a6);
    } else {
        CallBlend(fn, self, other, a2, a3, a4, a5, a6);
    }

    CALL(Surface_Unlock, other);
    CALL(Surface_Unlock, self);
    return 0;
}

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

GAME_EMPTY_INIT(0x540cd0, Polygon_StaticInit1)
GAME_EMPTY_INIT(0x540d00, Polygon_StaticInit2)
