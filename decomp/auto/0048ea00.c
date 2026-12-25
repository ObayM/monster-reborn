#include "../decomp.h"

/* thunk: tail-calls the thiscall method at Object_Ctor_496610 with the fixed object at 0x5f3418 as `this` */
GAME_FN(0x48ea00, CDECLCALL, uint32_t, sub_48ea00, (void)) {
    return CALL(Object_Ctor_496610, (void *)0x5f3418);
}
