#include "../decomp.h"

/* calls three virtual checks (vtable +0x1c, +0x20, +0x24) with the same argument; true only if all succeed */
GAME_FN(0x546350, THISCALL, uint32_t, sub_546350_546350, (uint32_t *self, uint32_t arg)) {
    uint32_t *vtbl = (uint32_t *)*self;
    if (CALL_THIS(vtbl[0x1c / 4], self, arg) == 0) {
        return 0;
    }
    vtbl = (uint32_t *)*self;
    if (CALL_THIS(vtbl[0x20 / 4], self, arg) == 0) {
        return 0;
    }
    vtbl = (uint32_t *)*self;
    return CALL_THIS(vtbl[0x24 / 4], self, arg) != 0;
}
