#include "../decomp.h"

/* Inserts a plugin into the shared plugin set while holding the game's critical section. */
GAME_FN(0x48ec20, STDCALL, uint32_t, AudioReaderFactory_AddPlugin, (uint32_t plugin)) {
    CALL(Lockable_Enter, ADDR(PluginLock));
    CALL(PluginSet_Insert, ADDR(PluginSet_Global), (uint32_t *)guest_frame(), plugin);
    return CALL(Lockable_Leave, ADDR(PluginLock));
}
