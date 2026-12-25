#include "../types/canvas.h"

/* the alpha byte, or 0 or 0xff by the key color when the canvas has no alpha */
GAME_FN(0x497720, THISCALL, uint32_t, Canvas_GetOpacity, (Canvas *self, int32_t x, int32_t y)) {
    if ((uint8_t)VCALL(self, CANVAS_HAS_ALPHA) != 0) {
        return CALL(Canvas_GetPixel, self, x, y) >> 0x18;
    }
    if (x < 0 || y < 0 || x >= self->clip_right || y >= self->clip_bottom) {
        return 0;
    }
    uint32_t cell = CALL(Canvas_GetPixel, self, x, y);
    return cell != CALL(Canvas_GetKeyColor, self) ? 0xff : 0;
}
