#include "../types/surface.h"

/* inverts a part of the surface, whichever kind of pixels it has. 0 if it worked */
static void invert_pixels_16(uint8_t *surface, uint32_t part, uint16_t bits)
{
    int32_t clipped[4];     /* left, top, right, bottom */
    int32_t *rect = (int32_t *)CALL(Canvas_ClipRect, surface, &clipped, part);
    int width = rect[2] - rect[0];
    int pitch = FIELD(int32_t, surface, 8);
    uint8_t *row = FIELD(uint8_t *, surface, 4) + rect[1] * pitch + rect[0] * 2;
    if (width < 0) width &= 7;
    for (int y = rect[3] - rect[1]; y > 0; y--, row += pitch)
        for (int x = 0; x < width; x++) ((uint16_t *)row)[x] ^= bits;
}
GAME_FN(0x4cc9c0, THISCALL, uint32_t, Surface_InvertRect, (Surface *self, uint32_t part))
{
    if (CALL(Surface_Lock, self)) return 1;
    uint8_t *blit = (uint8_t *)self + 0xc;
    switch (self->format) {
    case PIXELS_565: invert_pixels_16(blit, part, 0xffff); break;
    case PIXELS_555: invert_pixels_16(blit, part, 0x7fff); break;
    case PIXELS_RGB24:
    case PIXELS_BGR24:
        /* three bytes that aren't used */
        CALL(Surface_InvertRect24, (part & 0xffffff) | ((uint32_t)(uintptr_t)blit & 0xff000000), blit, part, part);
        break;
    case PIXELS_RGB32:
    case PIXELS_BGR32: CALL(Surface_InvertRect24In32, part, blit, part, part); break;
    case PIXELS_ALPHA565:
    case PIXELS_ALPHA555: CALL(Surface_InvertRect16A, part, blit, part, part); break;
    case PIXELS_RGBA32:
    case PIXELS_BGRA32: CALL(Surface_InvertRect32, part, blit, part, part); break;
    }
    CALL(Surface_Unlock, self);
    return 0;
}
