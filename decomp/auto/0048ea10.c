#include "../decomp.h"

/* registers a termination callback (atexit-style) */
GAME_FN(0x48ea10, CDECLCALL, uint32_t, PluginLock_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_PluginLock_Destruct);
}
