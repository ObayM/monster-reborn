#include "../decomp.h"

/* draws a bitmap rotated about an axis with perspective-like squeeze via a quad blit (calls Surface_DrawPolygon) */
GAME_FN(0x4223f0, CDECLCALL, uint32_t, Sprite_DrawSkewed, (uint32_t dev, uint32_t **obj, int32_t x, int32_t y, uint32_t ang)) {
    int32_t src[8];
    int32_t dst[8];
    int32_t A, B;
    int32_t t, c, W, r1, r2, x1;
    uint32_t p;

    CALL_THIS((*obj)[0x38 / 4], obj, (uint32_t)(uintptr_t)&A, (uint32_t)(uintptr_t)&B);

    src[0] = 0;
    src[1] = 0;
    src[2] = A - 1;
    src[3] = 0;
    src[4] = A - 1;
    src[5] = B - 1;
    src[6] = 0;
    src[7] = B - 1;

    t = GAME_VAR(int32_t, 0xa52ee8 + ((ang - 0x80) & 0x1ff) * 4) / 2;
    p = (uint32_t)GAME_VAR(int32_t, 0xa52ee8 + (ang & 0x1ff) * 4) * (uint32_t)A;
    c = (int32_t)p;
    W = (int32_t)((uint32_t)c + (((uint32_t)(c >> 31)) & 0xffffu)) >> 16;

    r1 = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), B, 0x10000, t + 0x10000);
    r2 = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), B, 0x10000, 0x10000 - t);

    x1 = x + (W - W / 2) - 1;

    dst[0] = x - W / 2;
    dst[1] = y - r2 / 2;
    dst[2] = x1;
    dst[3] = y - r1 / 2;
    dst[4] = x1;
    dst[5] = (r1 - r1 / 2) + y - 1;
    dst[6] = x - W / 2;
    dst[7] = (r2 - r2 / 2) + y - 1;

    return CALL(Surface_DrawPolygon, dev, (uint32_t)(uintptr_t)obj, (uint32_t)(uintptr_t)src, (uint32_t)(uintptr_t)dst, 0, 0, 4);
}
