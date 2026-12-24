#include "../decomp.h"

/* installs the vtable at 0x5dca50, then runs the base initializer on this */
GAME_FN(0x54ae10, THISCALL, uint32_t, sub_54ae10, (uint32_t *self)) {
    *self = 0x5dca50;
    return CALL_CDECL(0x494000, self);
}
