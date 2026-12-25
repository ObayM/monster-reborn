#include "../decomp.h"

/* Expands four dwords into an eight-dword stack block and forwards it to Canvas_DrawQuad. */
GAME_FN(0x49f700, THISCALL, uint32_t, Canvas_DrawQuadToRect, (void *self, uint32_t param1, uint32_t param2, const uint32_t *param3, uint32_t param4)) {
    volatile uint32_t *src = (volatile uint32_t *)param3;
    uint32_t a = src[0];
    uint32_t b = src[1];
    uint32_t c = src[2];
    uint32_t d = src[3];

    volatile uint32_t *block = (volatile uint32_t *)((uint8_t *)guest_frame() + 8);
    block[5] = d;
    block[7] = d;
    block[0] = a;
    block[4] = a;
    block[1] = b;
    block[2] = c;
    block[3] = b;
    block[6] = c;

    return CALL(Canvas_DrawQuad, self, param1, param2, (void *)block, param4, 1);
}
