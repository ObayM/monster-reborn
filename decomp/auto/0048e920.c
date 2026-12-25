#include "../decomp.h"

/* constructs the global plugin set and registers its cleanup */
GAME_FN(0x48e920, CDECLCALL, uint32_t, PluginSet_StaticInit, (void)) {
    CALL(PluginSet_ConstructGlobal);
    return CALL(PluginSet_RegisterExit);
}
