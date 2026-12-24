#include "../decomp.h"

/* initializes an object's vtable and its two embedded subobjects */
GAME_FN(0x411890, THISCALL, void, sub_411890, (uint32_t *self)) {
    *self = 0x5da68c;
    CALL_THIS(0x544a40, (uint32_t *)((uint8_t *)self + 0x10));
    CALL_THIS(0x549330, self);
}
