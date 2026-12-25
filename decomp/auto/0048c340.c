#include "../decomp.h"

/* Queries the status vtable at object offset 0xa4, with a secondary check unless flag 0x11 is set. */
GAME_FN(0x48c340, THISCALL, uint32_t, Balloon_IsReady, (uint8_t *self)) {
    uint32_t obj = *(uint32_t *)(self + 0xa4);
    uint8_t ok = (uint8_t)CALL_THIS(*(uint32_t *)(obj + 0x14), self + 0xa4);

    if (ok != 0 && self[0x11] == 0) {
        obj = *(uint32_t *)(self + 0xa4);
        ok = (uint8_t)CALL_THIS(*(uint32_t *)(obj + 0x18), self + 0xa4);
        if (ok == 0) {
            return 0;
        }
    }
    return 1;
}
