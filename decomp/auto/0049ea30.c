#include "../decomp.h"

/* Builds an eight-word modified copy of a four-word source block and passes it to Canvas_DrawQuadKeyed */
GAME_FN(0x49ea30, THISCALL, uint32_t, Canvas_DrawQuadToRectKeyed, (uint32_t self, uint32_t a1, uint32_t a2, uint32_t *src_in, uint32_t a4)) {
    uint32_t local[8];
    uint32_t *src;

    if (src_in == 0) {
        src = (uint32_t *)CALL(Canvas_GetBounds, self);
    } else {
        src = src_in;
    }

    local[0] = src[0];
    local[1] = src[1];
    local[2] = src[2] - 1u;
    local[3] = src[1];
    local[4] = src[0];
    local[5] = src[3] - 1u;
    local[6] = src[2] - 1u;
    local[7] = src[3] - 1u;

    return CALL(Canvas_DrawQuadKeyed, self, a1, a2, (uint32_t)&local[0], a4, 1u);
}
