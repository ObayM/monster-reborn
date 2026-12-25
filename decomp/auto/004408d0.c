#include "../decomp.h"

/* returns 0 if either of two embedded objects reports true from virtual slot 1 (thiscall, no args), otherwise 1 */
GAME_FN(0x4408d0, THISCALL, uint8_t, PositionDialog_IsIdle, (uint8_t *self)) {
    int i;
    for (i = 0; i < 2; i++) {
        uint8_t *obj = self + 0xe8 + i * 0xb8;
        uint32_t vtbl = *(uint32_t *)obj;
        uint32_t fn = *(uint32_t *)(vtbl + 4);
        if ((uint8_t)CALL_THIS(fn, obj) != 0)
            return 0;
    }
    return 1;
}
