#include "../decomp.h"

/* reads a 64-bit time value from the interface at self+0x1ac and returns it divided by 10000 */
GAME_FN(0x54c900, THISCALL, uint32_t, Timer_GetMS_54c900, (uint8_t *self)) {
    uint32_t obj = *(uint32_t *)(self + 0x1ac);
    if (obj == 0) {
        return 0xffffffffu;
    }

    uint32_t vtbl = *(uint32_t *)obj;
    uint32_t fn = *(uint32_t *)(vtbl + 0x24);
    uint8_t *frame = (uint8_t *)guest_frame();

    CALL_THIS(fn, vtbl, obj, frame);

    uint32_t hi = *(uint32_t *)(frame + 4);
    uint32_t lo = *(uint32_t *)(frame + 0);

    return CALL(alldiv_5c5000, lo, hi, 0x2710u, 0u);
}
