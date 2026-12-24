#include "../decomp.h"

/* Checks a global object and, in state 1, a second condition; returns false only if 0x5c1960 fails. */
GAME_FN(0x5c1530, CDECLCALL, uint32_t, sub_5c1530, (uint32_t param_1)) {
    uint32_t obj = GAME_VAR(uint32_t, 0xa538ac);
    uint32_t r;

    if (obj != 0) {
        uint32_t vtbl = *(uint32_t *)obj;
        uint32_t fn = *(uint32_t *)(vtbl + 0x1c);
        r = CALL_THIS(fn, obj);
        if ((uint8_t)r != 0 && GAME_VAR(uint32_t, 0xa538b0) == 1) {
            uint32_t r2 = CALL_CDECL(0x5c1960, (int32_t *)param_1);
            if ((uint8_t)r2 == 0) {
                return r2;
            }
            return (r2 & 0xffffff00u) | 1u;
        }
        return (r & 0xffffff00u) | 1u;
    }
    return 1;
}
