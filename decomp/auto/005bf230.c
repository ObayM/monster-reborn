#include "../decomp.h"

typedef uint64_t (__attribute__((cdecl)) *Fn3_64_5bf230)(uint32_t, uint32_t, uint32_t);

/* computes a 64-bit value from (p1,p2,p3), adds an offset when p2==0xb, and passes it to the 0x47fc80 method on the global's cached value */
GAME_FN(0x5bf230, THISCALL, uint32_t, sub_5bf230, (uint32_t self, uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t loc[7];
    uint32_t obj = GAME_VAR(uint32_t, 0x5f33e0);
    uint32_t fn = *(uint32_t *)(*(uint32_t *)obj + 4);
    uint64_t r;
    uint32_t lo, hi;

    loc[0] = GAME_VAR(uint32_t, 0x5f33e4);
    CALL_THIS(fn, obj, (uint32_t)(uintptr_t)&loc[2], (uint32_t)(uintptr_t)&loc[1]);

    if (p2 - 0xb > 3) {
        r = ((Fn3_64_5bf230)0x45c140)(p1, p2, p3);
    } else if (p2 == 0xb) {
        uint32_t *q;
        r = ((Fn3_64_5bf230)0x45c280)(p1, p2, p3);
        lo = (uint32_t)r;
        hi = (uint32_t)(r >> 32);
        loc[3] = lo;
        q = (uint32_t *)(uintptr_t)CALL_THIS(0x5bf1c0, self, (uint32_t)(uintptr_t)&loc[5], p1);
        return CALL_THIS(0x47fc80, loc[0], q[0] + lo, hi + q[1]);
    } else if (p2 == 0xd) {
        r = ((Fn3_64_5bf230)0x45c140)(p1, p2, 0);
    } else {
        r = ((Fn3_64_5bf230)0x45c140)(p1, p2, 1);
    }
    lo = (uint32_t)r;
    hi = (uint32_t)(r >> 32);
    return CALL_THIS(0x47fc80, loc[0], lo, hi);
}
