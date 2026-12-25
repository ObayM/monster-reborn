#include "../decomp.h"

/* static initializer: registers CardDescFile_Destroy as an atexit callback */
GAME_FN(0x401e40, CDECLCALL, uint32_t, CardDescFile_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_CardDescFile_Destroy);
}
