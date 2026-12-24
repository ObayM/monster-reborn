#include "../decomp.h"

/* calls 0x543be0 on a temp object with (&arg1, this+4), destroys the temp, then releases the refcounted string arg2 */
GAME_FN(0x55da10, THISCALL, uint32_t, sub_55da10_55da10, (uint32_t self, uint32_t arg1, uint8_t *arg2, uint32_t arg3, uint32_t arg4)) {
    uint32_t tmp[12];
    uint32_t r;
    uint8_t c;
    CALL_THIS(0x540e20, (uint32_t)tmp);
    r = CALL_THIS(0x543be0, (uint32_t)tmp, (uint32_t)STACK_ARGS(uint32_t, 0), self + 4);
    CALL_THIS(0x540e80, (uint32_t)tmp);
    if (arg2 != 0) {
        c = arg2[-1];
        if (c != 0 && c != 0xff) {
            arg2[-1] = (uint8_t)(c - 1);
            return r;
        }
        CALL_CDECL(0x54a2d0, (uint32_t)(arg2 - 1));
    }
    return r;
}
