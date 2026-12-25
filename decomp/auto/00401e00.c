#include "../decomp.h"

/* static initializer: registers CardIndexFile_Destroy as an atexit callback */
GAME_FN(0x401e00, CDECLCALL, uint32_t, CardIndexFile_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_CardIndexFile_Destroy);
}
