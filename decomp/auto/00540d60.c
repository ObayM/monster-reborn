#include "../decomp.h"

GAME_FN(0x540d60, CDECLCALL, uint32_t, CurrentDir_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_CurrentDir_Destroy);
}
