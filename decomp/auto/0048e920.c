#include "../decomp.h"

/* calls two helpers in sequence and returns the second helper's result */
GAME_FN(0x48e920, CDECLCALL, uint32_t, PluginSet_StaticInit, (void)) {
    CALL(PluginSet_ConstructGlobal);
    return CALL(PluginSet_RegisterExit);
}
