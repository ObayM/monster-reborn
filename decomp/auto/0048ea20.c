#include "../decomp.h"

/* runs a one-time initialization guarded by a flag byte */
GAME_FN(0x48ea20, CDECLCALL, void, PluginLock_Destruct, (void)) {
    uint8_t flags = PluginLock_Destroyed;
    if ((flags & 1) != 0)
        return;
    PluginLock_Destroyed = (uint8_t)(flags | 1);
    CALL(Lockable_Destruct, (void *)0x5f3418);
}
