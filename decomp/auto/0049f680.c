#include "../types/canvas.h"

/* draws with the source's bounds rectangle turned into the four texture corners */
GAME_FN(0x49f680, THISCALL, uint32_t, Canvas_DrawRectToQuad, (void *self, CanvasRef *dest, uint32_t *rect, int *at, int *clip)) {
    if (rect == NULL) {
        rect = (uint32_t *)CALL(Canvas_GetBounds, dest->canvas);
    }
    uint32_t uv[8] = {
        rect[0], rect[1],
        rect[2], rect[1],
        rect[0], rect[3],
        rect[2], rect[3],
    };
    return CALL(Canvas_DrawQuad, self, dest, uv, at, clip, 0);
}
