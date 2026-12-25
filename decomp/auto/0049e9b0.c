#include "../decomp.h"

/* builds an 8-dword block from the rect (right and bottom decremented) and forwards it to Canvas_DrawQuadKeyed */
GAME_FN(0x49e9b0, THISCALL, uint32_t, Canvas_DrawRectToQuadKeyed, (uint32_t self, uint32_t ctx, uint32_t rect, uint32_t pos, uint32_t params)) {
    int32_t quad[8];

    if (rect == 0) {
        rect = CALL(Canvas_GetBounds, FIELD(uint32_t, ctx, 8));
    }
    int32_t *src = (int32_t *)rect;

    quad[0] = src[0];
    quad[1] = src[1];
    quad[2] = src[2] - 1;
    quad[3] = src[1];
    quad[4] = src[0];
    quad[5] = src[3] - 1;
    quad[6] = src[2] - 1;
    quad[7] = src[3] - 1;

    return CALL(Canvas_DrawQuadKeyed, self, ctx, (uint32_t)(uintptr_t)quad, pos, params, 0);
}
