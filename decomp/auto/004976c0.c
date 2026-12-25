#include "../types/canvas.h"

/* bounds-check (x,y) against the clip rect; on success store the pixel color (24 bits) as key color and return 0, else 1 */
GAME_FN(0x4976c0, THISCALL, uint32_t, Canvas_SetKeyFromPixel, (Canvas *self, int32_t x, int32_t y)) {
    if (x < self->clip_left || x >= self->clip_right || y < self->clip_top || y >= self->clip_bottom) {
        return 1;
    }
    uint32_t color = CALL(Canvas_GetPixel, self, x, y);
    self->key_color = color & 0xffffff;
    return 0;
}
