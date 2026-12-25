#include "../decomp.h"

/* runs three sub-object cleanup/initialization calls on a larger object */
GAME_FN(0x4105c0, THISCALL, uint32_t, sub_4105c0, (void *self)) {
    CALL(sub_547880, (uint8_t *)self + 0x7e0);
    CALL(sub_4a6680, (uint8_t *)self + 0x5cc);
    return CALL(sub_566300, self);
}
