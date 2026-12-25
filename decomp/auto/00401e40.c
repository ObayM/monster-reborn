#include "../decomp.h"

/* registers the function at CardDescFile_Destroy with the engine (static initializer shim) */
GAME_FN(0x401e40, CDECLCALL, uint32_t, CardDescFile_RegisterExit, (void)) {
    return CALL(Exit_Register, (void *)AT_CardDescFile_Destroy);
}
