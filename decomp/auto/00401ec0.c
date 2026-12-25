#include "../decomp.h"

/* registers the cleanup routine at DialogIndexFile_Destroy to run at process exit */
GAME_FN(0x401ec0, CDECLCALL, uint32_t, DialogIndexFile_RegisterExit, (void)) {
    return CALL(Exit_Register, (uint32_t)AT_DialogIndexFile_Destroy);
}
