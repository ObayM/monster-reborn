#include "../decomp.h"

/* calls a setup routine then tail-calls the next one */
GAME_FN(0x48e9f0, CDECLCALL, uint32_t, PluginLock_StaticInit, (void)) {
    CALL(PluginLock_Construct);
    return CALL(PluginLock_RegisterExit);
}
