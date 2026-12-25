#include "../decomp.h"

/* Builds an eight-word modified copy of a four-word source block and passes it to Canvas_DrawQuadKeyed */
GAME_FN(0x49ea30, THISCALL, uint32_t, Canvas_DrawQuadToRectKeyed, (uint32_t self, uint32_t arg_ctx, uint32_t arg_uv, uint32_t *src_rect, uint32_t arg_params)) {
    uint32_t quad[8];

    if (src_rect == NULL) {
        src_rect = (uint32_t *)CALL(Canvas_GetBounds, self);
    }

    quad[0] = src_rect[0];
    quad[1] = src_rect[1];
    quad[2] = src_rect[2] - 1u;
    quad[3] = src_rect[1];
    quad[4] = src_rect[0];
    quad[5] = src_rect[3] - 1u;
    quad[6] = src_rect[2] - 1u;
    quad[7] = src_rect[3] - 1u;

    return CALL(Canvas_DrawQuadKeyed, self, arg_ctx, arg_uv, (uint32_t)quad, arg_params, 1u);
}
