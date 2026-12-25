#include "../decomp.h"

/* registers DialogTextFile_Destroy to run at process exit */
GAME_FN(0x401f00, CDECLCALL, uint32_t, DialogTextFile_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_DialogTextFile_Destroy);
}
