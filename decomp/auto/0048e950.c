#include "../decomp.h"

/* registers the handler/label at PluginSet_Destruct with the runtime routine at Exit_Register */
GAME_FN(0x48e950, CDECLCALL, uint32_t, PluginSet_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_PluginSet_Destruct);
}
