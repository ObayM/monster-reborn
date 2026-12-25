#include "../decomp.h"

/* registers the destructor of the global plugin set with the C library's atexit */
GAME_FN(0x48e950, CDECLCALL, uint32_t, PluginSet_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_PluginSet_Destruct);
}
