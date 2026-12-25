#include "../decomp.h"

/* constructs the global plugin set; the two byte arguments are dummies the stack happens to hold */
GAME_FN(0x48e930, CDECLCALL, uint32_t, PluginSet_ConstructGlobal, (void)) {
    return CALL(PluginSet_Construct, &PluginSet_Global, &ORIG_STACK(uint8_t, 3), &ORIG_STACK(uint8_t, 2));
}
