#include "../decomp.h"

/* builds an 8-dword block from p (with p[2], p[3] decremented) and forwards it to Canvas_DrawQuadKeyed */
GAME_FN(0x49e9b0, THISCALL, uint32_t, Canvas_DrawRectToQuadKeyed, (uint32_t self, uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    uint32_t arr[8];
    uint32_t p = b;
    uint32_t *src;

    if (p == 0) {
        p = CALL(Canvas_GetBounds, *(uint32_t *)(a + 8));
    }
    src = (uint32_t *)p;

    arr[0] = src[0];
    arr[1] = src[1];
    arr[2] = src[2] - 1;
    arr[3] = src[1];
    arr[4] = src[0];
    arr[5] = src[3] - 1;
    arr[6] = src[2] - 1;
    arr[7] = src[3] - 1;

    return CALL(Canvas_DrawQuadKeyed, self, a, (uint32_t)(uintptr_t)arr, c, d, 0);
}
