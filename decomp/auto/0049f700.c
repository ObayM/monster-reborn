#include "../decomp.h"

/* Expands four rect dwords into an eight-dword stack block and forwards it to Canvas_DrawQuad. */
GAME_FN(0x49f700, THISCALL, uint32_t, Canvas_DrawQuadToRect, (void *self, uint8_t *src, int *uv, const uint32_t *rect, int *clip)) {
    uint32_t left = rect[0];
    uint32_t top = rect[1];
    uint32_t right = rect[2];
    uint32_t bottom = rect[3];

    volatile uint32_t *points = (volatile uint32_t *)((uint8_t *)guest_frame() + 8);
    points[5] = bottom;
    points[7] = bottom;
    points[0] = left;
    points[4] = left;
    points[1] = top;
    points[2] = right;
    points[3] = top;
    points[6] = right;

    return CALL(Canvas_DrawQuad, self, src, uv, (int *)points, clip, 1);
}
