#include "../decomp.h"

/* static initializer: registers a shutdown/cleanup routine at CurrentDir_Destroy with the C runtime */
GAME_FN(0x540d60, CDECLCALL, uint32_t, CurrentDir_RegisterExit, (void)) {
    return CALL(Exit_Register, (void *)AT_CurrentDir_Destroy);
}
