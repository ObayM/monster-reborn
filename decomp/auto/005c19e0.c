#include "../decomp.h"

/* checks a global singleton, invokes its vtable slot 5 if present, then runs the teardown; returns true */
GAME_FN(0x5c19e0, CDECLCALL, int32_t, sub_5c19e0, (void)) {
    uint32_t obj = GAME_VAR(uint32_t, 0xa538ac);
    if (obj != 0) {
        uint32_t *vtbl = (uint32_t *)FIELD(uint32_t, (void *)obj, 0);
        CALL_THIS(vtbl[0x14 / 4], (void *)obj);
    }
    CALL_CDECL(0x5c1a00);
    return 1;
}
