#include "../decomp.h"

/* calls method at PluginSet_Construct on global PluginSet_Global with two dummy byte outputs */
GAME_FN(0x48e930, CDECLCALL, uint32_t, PluginSet_ConstructGlobal, (void)) {
    return CALL(PluginSet_Construct, (void *)0x5f3438, &ORIG_STACK(uint8_t, 3), &ORIG_STACK(uint8_t, 2));
}
