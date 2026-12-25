#include "../decomp.h"

/* Makes a DirectDraw clipper for the window and sets it on the surface. */
GAME_FN(0x4a82f0, THISCALL, uint32_t, Clipper_Attach, (uint32_t self, uint32_t arg1, uint32_t arg2)) {
    uint32_t thread = CALL(ThreadTable_GetDisplay);
    uint32_t obj = *(uint32_t *)(thread + 8);
    if (obj == 0) {
        return 1;
    }

    uint32_t outptr = self + 4;
    uint32_t vtbl = *(uint32_t *)obj;
    uint32_t fn = *(uint32_t *)(vtbl + 0x10);
    uint32_t r = CALL_STD(fn, obj, 0, outptr, 0);
    if (r != 0) {
        return 2;
    }

    uint32_t obj2 = *(uint32_t *)(self + 4);
    uint32_t vtbl2 = *(uint32_t *)obj2;
    uint32_t fn2 = *(uint32_t *)(vtbl2 + 0x20);
    r = CALL_STD(fn2, obj2, 0, arg2);
    if (r != 0) {
        return 3;
    }

    uint32_t manager = CALL(Surface_GetDirectDraw, arg1);
    uint32_t field = *(uint32_t *)(self + 4);
    uint32_t vtbl3 = *(uint32_t *)manager;
    uint32_t fn3 = *(uint32_t *)(vtbl3 + 0x70);
    r = CALL_STD(fn3, manager, field);
    return (r != 0) ? 4 : 0;
}
