#include "../decomp.h"

/* forwards a fixed code pointer (DirectInput_DestructHolder) to the routine at Exit_Register */
GAME_FN(0x4a6370, CDECLCALL, uint32_t, DirectInput_RegisterHolderExit, (void)) {
    return CALL(Exit_Register, AT_DirectInput_DestructHolder);
}
