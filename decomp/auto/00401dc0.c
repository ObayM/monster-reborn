#include "../decomp.h"

/* static initializer: registers CardNameFile_Destroy as an atexit/onexit callback */
GAME_FN(0x401dc0, CDECLCALL, uint32_t, CardNameFile_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_CardNameFile_Destroy);
}
