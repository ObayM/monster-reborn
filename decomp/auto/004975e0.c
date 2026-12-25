#include "../types/canvas.h"

/* fills a 32-bit pixel buffer (or a sub-rectangle of it) with a color; returns 1 if there is no buffer */
GAME_FN(0x4975e0, THISCALL, uint32_t, Canvas_FillRect, (Canvas *self, int32_t color, int32_t *rect)) {
    uint32_t *pixels = self->pixels;
    if (pixels == NULL) {
        return 1;
    }
    if (color == -1) {
        color = self->fill_color;
    }
    if (rect == NULL) {
        uint32_t count = (uint32_t)(self->clip_bottom * self->clip_right);
        uint32_t *p = pixels;
        while (count != 0) {
            *p++ = (uint32_t)color;
            count--;
        }
        return 0;
    }
    int32_t y0 = rect[1];
    int32_t y1 = rect[3];
    int32_t x0 = rect[0];
    uint32_t width = (uint32_t)(rect[2] - x0);
    uint8_t *row = (uint8_t *)pixels + (uint32_t)((self->clip_right * y0 + x0) * 4);
    if (y0 < y1) {
        int32_t rows = y1 - y0;
        do {
            uint32_t *p = (uint32_t *)row;
            uint32_t count = width;
            while (count != 0) {
                *p++ = (uint32_t)color;
                count--;
            }
            row += self->pitch;
            rows--;
        } while (rows != 0);
    }
    return 0;
}
