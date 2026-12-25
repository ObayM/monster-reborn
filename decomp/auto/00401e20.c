#include "../decomp.h"

/* forwards to two helper routines in sequence */
GAME_FN(0x401e20, CDECLCALL, uint32_t, CardDescFile_StaticInit, (void)) {
    CALL(CardDescFile_Construct);
    return CALL(CardDescFile_RegisterExit);
}
