#include "../decomp.h"

/* runs a helper on the game's two critical-section-protected structures */
GAME_FN(0x48ec20, STDCALL, uint32_t, AudioReaderFactory_AddPlugin, (uint32_t param_1)) {
    CALL(Lockable_Enter, ADDR(PluginLock));
    CALL(PluginSet_Insert, ADDR(PluginSet_Global), (uint8_t *)guest_frame() + 0, param_1);
    return CALL(Lockable_Leave, ADDR(PluginLock));
}
