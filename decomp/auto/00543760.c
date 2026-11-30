#include "../decomp.h"

/* re-syncs the object's cached value: releases the resource at +4 via 0x5c5767, then stores the result of virtual method 0x2c into +0x10 */
GAME_FN(0x543760, THISCALL, void, sub_543760_543760, (uint32_t *self)) {
    if (self[1] != 0) {
        CALL_CDECL(0x5c5767, self[1], self[0xb], 0);
    }
    self[4] = CALL_THIS(((uint32_t *)self[0])[0x2c / 4], self);
}
