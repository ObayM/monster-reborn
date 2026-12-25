#include "../decomp.h"

/* Draws a 3-part wipe/transition effect via the p1 surface vtable: with progress p6 >= 0x100 does one plain draw, otherwise a centred band plus a 32-step edge strip. */
GAME_FN(0x4246f0, CDECLCALL, uint32_t, Transition_DrawWipe, (uint32_t *p1, uint32_t p2, uint32_t *p3, uint32_t p4, uint32_t p5, int32_t p6)) {
    int32_t loc[9];
    int32_t orig = p6;
    int32_t H, half, prod, e, X, Y, i;

    if (p6 < 0) {
        return 0;
    }
    if (p6 >= 0x100) {
        return CALL_THIS(((uint32_t *)*p1)[3], p1, p2, p4, p5, 0, 0, 0);
    }

    CALL_THIS(((uint32_t *)*p3)[14], p3, (uint32_t)(uintptr_t)&loc[0], (uint32_t)(uintptr_t)&p6);
    H = p6;
    half = H / 2;
    loc[2] = 0;
    loc[1] = 0;
    prod = (int32_t)((uint32_t)half * (uint32_t)orig);
    e = (int32_t)((uint32_t)prod + (uint32_t)((prod >> 31) & 0xff)) >> 8;
    loc[3] = loc[0];
    loc[4] = half - e;

    CALL_THIS(((uint32_t *)*p1)[3], p1, (uint32_t)(uintptr_t)p3, p4, p5, (uint32_t)(uintptr_t)&loc[1], 0, 0);

    {
        int32_t old4 = loc[4];
        int32_t h2 = H / 2;
        loc[2] = old4;
        loc[4] = h2 + e;
        CALL_THIS(((uint32_t *)*p1)[3], p1, p2, p4, (uint32_t)(old4 + (int32_t)p5), (uint32_t)(uintptr_t)&loc[1], 0, 0);
    }

    {
        int32_t v = loc[4];
        loc[2] = v;
        loc[4] = H;
        CALL_THIS(((uint32_t *)*p1)[3], p1, (uint32_t)(uintptr_t)p3, p4, (uint32_t)(v + (int32_t)p5), (uint32_t)(uintptr_t)&loc[1], 0, 0);
    }

    loc[5] = loc[1];
    loc[6] = loc[2];
    loc[7] = loc[3];
    loc[8] = loc[4];

    half = H / 2;
    X = half - e - 0x20;
    Y = half + e + 0x20;

    for (i = 0; i < 0x20; i++) {
        if (i != 0) {
            X = loc[4];
            Y = loc[6];
        }
        loc[8] = Y;
        loc[6] = Y - 1;
        loc[2] = X;
        loc[4] = X + 1;
        CALL_THIS(((uint32_t *)*p1)[6], p1, p2, p4, (uint32_t)(X + (int32_t)p5), (uint32_t)(i * 8), (uint32_t)(uintptr_t)&loc[1], 0, 0);
        CALL_THIS(((uint32_t *)*p1)[6], p1, p2, p4, (uint32_t)(loc[6] + (int32_t)p5), (uint32_t)(i * 8), (uint32_t)(uintptr_t)&loc[5], 0, 0);
    }
    return 0;
}
