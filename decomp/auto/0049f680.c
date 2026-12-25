#include "../decomp.h"

/* builds an 8-dword block from a 4-dword source (defaulting via Canvas_GetBounds) and forwards it to Canvas_DrawQuad */
GAME_FN(0x49f680, THISCALL, uint32_t, Canvas_DrawRectToQuad, (void *self, uint8_t *p1, uint32_t *src, uint32_t p3, uint32_t p4)) {
    uint32_t block[8];

    if (src == NULL) {
        src = (uint32_t *)CALL(Canvas_GetBounds, *(uint32_t *)(p1 + 8));
    }
    block[0] = src[0];
    block[1] = src[1];
    block[2] = src[2];
    block[3] = src[1];
    block[4] = src[0];
    block[5] = src[3];
    block[6] = src[2];
    block[7] = src[3];
    return CALL(Canvas_DrawQuad, self, p1, block, p3, p4, 0);
}
