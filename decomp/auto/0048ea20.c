#include "../decomp.h"

/* runs a one-time shutdown guarded by a flag byte */
GAME_FN(0x48ea20, CDECLCALL, void, PluginLock_Destruct, (void)) {
    if (PluginLock_Destroyed & 1)
        return;
    PluginLock_Destroyed |= 1;
    CALL(Lockable_Destruct, (void *)ADDR(PluginLock));
}
