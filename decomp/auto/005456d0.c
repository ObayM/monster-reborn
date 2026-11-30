#include "../decomp.h"

/* forwards `this` to sub_5456e0 with 0x3c and returns `this` */
GAME_FN(0x5456d0, THISCALL, uint32_t, sub_5456d0, (uint32_t self)) {
    CALL_THIS(0x5456e0, self, 0x3c);
    return self;
}
