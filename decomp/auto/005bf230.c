#include "../decomp.h"

GAME_FN(0x5bf230, THISCALL, uint32_t, Pointer_MoveTo, (uint32_t self, uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t loc[7];
    uint32_t obj = (uint32_t)Mouse_Object;
    uint32_t fn = *(uint32_t *)(*(uint32_t *)obj + 4);
    uint64_t r;
    uint32_t lo, hi;

    loc[0] = Pointer_Object;
    CALL_THIS(fn, obj, (uint32_t)(uintptr_t)&loc[2], (uint32_t)(uintptr_t)&loc[1]);

    if (p2 - 0xb > 3) {
        r = CALL64(Place_GetScreenPos, p1, p2, p3);
    } else if (p2 == 0xb) {
        uint32_t *q;
        r = CALL64(Place_GetZonePos, p1, p2, p3);
        lo = (uint32_t)r;
        hi = (uint32_t)(r >> 32);
        loc[3] = lo;
        q = (uint32_t *)(uintptr_t)CALL_THIS(AT_Cursor_GetHandOffset, self, (uint32_t)(uintptr_t)&loc[5], p1);
        return CALL_THIS(AT_PointerGlide_StartIfKeysUsed, loc[0], q[0] + lo, hi + q[1]);
    } else if (p2 == 0xd) {
        r = CALL64(Place_GetScreenPos, p1, p2, 0);
    } else {
        r = CALL64(Place_GetScreenPos, p1, p2, 1);
    }
    lo = (uint32_t)r;
    hi = (uint32_t)(r >> 32);
    return CALL_THIS(AT_PointerGlide_StartIfKeysUsed, loc[0], lo, hi);
}
