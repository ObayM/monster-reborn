#include "../decomp.h"

/* runs three sub-object cleanup/initialization calls on a larger object */
GAME_FN(0x4105c0, THISCALL, void, sub_4105c0_4105c0, (void *self)) {
    CALL_THIS(0x547880, (uint8_t *)self + 0x7e0);
    CALL_THIS(0x4a6680, (uint8_t *)self + 0x5cc);
    CALL_THIS(0x566300, self);
}
