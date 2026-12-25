#include "../decomp.h"

/* thunk: invokes the thiscall function at Object_Ctor_496610 on the global object at 0x5f34f8 */
GAME_FN(0x4954e0, CDECLCALL, uint32_t, sub_4954e0, (void)) {
    return CALL(Object_Ctor_496610, (void *)0x5f34f8);
}
