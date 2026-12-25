#include "../decomp.h"

/* thunk: tail-calls the thiscall method at Lockable_Construct with the fixed object at PluginLock as `this` */
GAME_FN(0x48ea00, CDECLCALL, uint32_t, PluginLock_Construct, (void)) {
    return CALL(Lockable_Construct, (void *)0x5f3418);
}
