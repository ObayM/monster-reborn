#include "../decomp.h"

/* Builds the source quad and the rotated/scaled destination quad for an object's vtable size, then submits them to Surface_DrawPolygon */
GAME_FN(0x422540, CDECLCALL, uint32_t, sub_422540,
        (uint32_t ctx, uint32_t obj, uint32_t p, uint32_t q, uint32_t mode, uint32_t scale))
{
    uint32_t W;
    uint32_t A[8];
    uint32_t B[8];
    uint32_t ebx = obj;
    uint32_t vtbl;
    uint32_t method;
    uint32_t w1;
    uint32_t h1;
    uint32_t H;

    vtbl = FIELD(uint32_t, (void *)ebx, 0);
    method = FIELD(uint32_t, (void *)vtbl, 0x38);
    CALL_THIS(method, (void *)ebx, &W, &obj);

    w1 = W - 1;
    h1 = obj;
    B[0] = 0;
    B[1] = 0;
    B[2] = w1;
    B[3] = 0;
    B[4] = w1;
    B[5] = h1 - 1;
    B[6] = 0;
    B[7] = h1 - 1;

    H = h1;
    if (scale != 0) {
        W = CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), W, scale, 0x10000);
        obj = CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), h1, scale, 0x10000);
        H = obj;
    }

    if (mode == 0x5a) {
        A[0] = H + p - 1;
        A[1] = q;
        A[2] = H + p - 1;
        A[3] = W + q - 1;
        A[4] = p;
        A[5] = W + q - 1;
        A[6] = p;
        A[7] = q;
    } else if (mode == 0xb4) {
        A[0] = W + p - 1;
        A[1] = H + q - 1;
        A[2] = p;
        A[3] = H + q - 1;
        A[4] = p;
        A[5] = q;
        A[6] = W + p - 1;
        A[7] = q;
    } else if (mode == 0x10e) {
        A[0] = p;
        A[1] = W + q - 1;
        A[2] = p;
        A[3] = q;
        A[4] = H + p - 1;
        A[5] = q;
        A[6] = H + p - 1;
        A[7] = W + q - 1;
    } else {
        A[0] = p;
        A[1] = q;
        A[2] = W + p - 1;
        A[3] = q;
        A[4] = W + p - 1;
        A[5] = H + q - 1;
        A[6] = p;
        A[7] = H + q - 1;
    }

    return CALL(Surface_DrawPolygon, (void *)ctx, (void *)ebx, &B[0], &A[0], 0, 0, 4);
}
