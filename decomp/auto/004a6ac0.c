#include "../decomp.h"

/* sets vtable to 0x5dc6c0, runs two cleanup calls, then calls sub_494000(this); returns its result */
GAME_FN(0x4a6ac0, THISCALL, uint32_t, sub_4a6ac0, (uint32_t *self)) {
    *self = 0x5dc6c0;
    CALL(sub_4a6c60, self);
    CALL(ComThread_Release);
    return CALL(sub_494000, (uint32_t)self);
}
