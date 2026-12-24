#include "../decomp.h"

/* runs the three cached-state updates, then refreshes the cached value/flag and returns it */
GAME_FN(0x47bd70, THISCALL, uint32_t, RefreshCache_47bd70, (uint8_t *self)) {
    uint32_t v = CALL_THIS(0x563120, self - 0x3b8);
    CALL_THIS(0x5634c0, self - 0x3c4, 1);
    CALL_THIS(0x563f70, self - 0x3c4, v);
    uint32_t r = *(uint32_t *)(self - 0x2d4);
    *(uint32_t *)(self + 0x8) = r;
    *(uint8_t *)(self + 0xc) = 1;
    return r;
}
