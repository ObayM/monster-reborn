#include "../decomp.h"

GAME_FN(0x401ee0, CDECLCALL, uint32_t, DialogTextFile_StaticInit, (void)) {
    CALL(DialogTextFile_Construct);
    return CALL(DialogTextFile_RegisterExit);
}
