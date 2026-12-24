#include "../decomp.h"

/* draws a rotated, scaled quad: builds dest/src quads and calls the blit routine at 0x5203c0 */
GAME_FN(0x422a20, CDECLCALL, uint32_t, Surface_DrawRotated_422a20, (void *target, void *obj, int32_t x, int32_t y, uint32_t angle, int32_t sw, int32_t sh, uint32_t a8)) {
    int32_t out[2] = {0, 0};
    int32_t dst[8];
    int32_t src[8];
    int32_t w, h, c, s;
    uint32_t vt = FIELD(uint32_t, obj, 0);

    CALL_THIS(FIELD(uint32_t, vt, 0x38), obj, &out[0], &out[1]);
    if (sw == 0 || sh == 0) {
        return 0;
    }
    w = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), out[0] - 1, sw, 0x10000);
    h = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), out[1] - 1, sh, 0x10000);
    *(int32_t *)((uint8_t *)guest_frame() + 0x70) = h;
    if (w == 0 || h == 0) {
        return 0;
    }

    {
        int32_t o6 = FIELD(int32_t, obj, 0x18);
        int32_t o7 = FIELD(int32_t, obj, 0x1c);
        int32_t o8 = FIELD(int32_t, obj, 0x20);
        int32_t o9 = FIELD(int32_t, obj, 0x24);
        src[0] = o6;      src[1] = o7;
        src[2] = o8 - 1;  src[3] = o7;
        src[4] = o8 - 1;  src[5] = o9 - 1;
        src[6] = o6;      src[7] = o9 - 1;
    }

    c = GAME_VAR(int32_t, 0xa52ee8 + ((angle & 0x1ff) * 4));
    s = GAME_VAR(int32_t, 0xa52ee8 + (((angle - 0x80) & 0x1ff) * 4));

    {
        int32_t nx = -(w / 2);
        int32_t ny = -(h / 2);
        int32_t px = (w + 1) / 2;
        int32_t py = (h + 1) / 2;

#define MUL(p, q) ((uint32_t)(p) * (uint32_t)(q))
        dst[0] = ((int32_t)(MUL(nx, c) - MUL(ny, s)) >> 16) + x;
        dst[1] = ((int32_t)(MUL(ny, c) + MUL(nx, s)) >> 16) + y;
        dst[2] = ((int32_t)(MUL(px, c) - MUL(ny, s)) >> 16) + x;
        dst[3] = ((int32_t)(MUL(ny, c) + MUL(px, s)) >> 16) + y;
        dst[4] = ((int32_t)(MUL(px, c) - MUL(py, s)) >> 16) + x;
        dst[5] = ((int32_t)(MUL(py, c) + MUL(px, s)) >> 16) + y;
        dst[6] = ((int32_t)(MUL(nx, c) - MUL(py, s)) >> 16) + x;
        dst[7] = ((int32_t)(MUL(py, c) + MUL(nx, s)) >> 16) + y;
#undef MUL
    }

    return CALL_THIS(0x5203c0, target, obj, src, dst, a8, 0, 4);
}
