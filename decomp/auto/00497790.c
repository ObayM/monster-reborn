#include "../types/canvas.h"

/* returns the pixel at (x, y), or 0 if out of bounds */
GAME_FN(0x497790, THISCALL, uint32_t, Canvas_GetPixel, (Canvas *canvas, int32_t x, int32_t y)) {
    int32_t width = canvas->clip_right;
    int32_t height = canvas->clip_bottom;
    if (x < 0 || y < 0 || x >= width || y >= height) {
        return 0;
    }
    return canvas->pixels[width * y + x];
}
