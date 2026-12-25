#include "../decomp.h"

/* registers DialogIndexFile_Destroy to run at process exit */
GAME_FN(0x401ec0, CDECLCALL, uint32_t, DialogIndexFile_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_DialogIndexFile_Destroy);
}
