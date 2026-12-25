#include "../decomp.h"

/* registers DirectInput_DestructHolder with the C library's atexit */
GAME_FN(0x4a6370, CDECLCALL, uint32_t, DirectInput_RegisterHolderExit, (void)) {
    return CALL(Exit_Register, AT_DirectInput_DestructHolder);
}
