#include "../types/surface.h"

/* clears the alpha byte (offset 3 of each 32-bit pixel) in a rect of the surface when the format is 7 or 8 */
GAME_FN(0x4ab380, THISCALL, uint32_t, Surface_ClearAlphaRect, (Surface *self)) {
    uint32_t buf[4];
    uint32_t error = CALL(Surface_Lock, self);
    if (error != 0) {
        return error;
    }
    int32_t format = self->format;
    if (format == PIXELS_RGB32 || format == PIXELS_BGR32) {
        int32_t *rect = (int32_t *)CALL(Canvas_ClipRect, &self->ready, buf, 0);
        int32_t pitch = self->pitch;
        uint8_t *pixels = self->pixels;
        int32_t left = rect[0];
        int32_t top = rect[1];
        int32_t width = rect[2] - left;
        int32_t bottom = rect[3];
        int32_t rest = width & 7;
        int32_t whole = width >> 3;
        if (top < bottom) {
            uint8_t *row = pixels + top * pitch + left * 4;
            int32_t rows = bottom - top;
            do {
                uint8_t *p = row;
                if (whole > 0) {
                    int32_t count = whole;
                    do {
                        p[3] = 0; p[7] = 0; p[0xb] = 0; p[0xf] = 0;
                        p[0x13] = 0; p[0x17] = 0; p[0x1b] = 0; p[0x1f] = 0;
                        p += 0x20;
                        count--;
                    } while (count != 0);
                }
                if (rest > 0) {
                    uint8_t *q = p + 3;
                    int32_t count = rest;
                    do {
                        *q = 0;
                        q += 4;
                        count--;
                    } while (count != 0);
                }
                row += pitch;
                rows--;
            } while (rows != 0);
        }
    }
    return CALL(Surface_Unlock, self);
}
