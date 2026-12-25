#include "../decomp.h"

/* runs two initialization routines in sequence and returns the second one's result */
GAME_FN(0x401ea0, CDECLCALL, uint32_t, DialogIndexFile_StaticInit, (void)) {
    CALL(DialogIndexFile_Construct);
    return CALL(DialogIndexFile_RegisterExit);
}
