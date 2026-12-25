#include "../decomp.h"

/* thunk: tail-calls the thiscall method Lockable_Construct with the global PluginLock object as `this` */
GAME_FN(0x48ea00, CDECLCALL, uint32_t, PluginLock_Construct, (void)) {
    return CALL(Lockable_Construct, (void *)ADDR(PluginLock));
}
