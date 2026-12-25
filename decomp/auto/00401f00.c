#include "../decomp.h"

/* registers a callback (address DialogTextFile_Destroy) with a runtime helper */
GAME_FN(0x401f00, CDECLCALL, uint32_t, DialogTextFile_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_DialogTextFile_Destroy);
}
