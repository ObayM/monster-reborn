#include "../decomp.h"

/* returns 0 if either of two embedded objects reports true from vtable slot 1, otherwise 1 */
GAME_FN(0x4408d0, THISCALL, uint32_t, sub_4408d0_ADDR, (uint8_t *self)) {
    int i;
    for (i = 0; i < 2; i++) {
        uint8_t *obj = self + 0xe8 + i * 0xb8;
        uint32_t *vtable = *(uint32_t **)obj;
        if ((uint8_t)CALL_THIS(vtable[1], obj) != 0)
            return 0;
    }
    return 1;
}
