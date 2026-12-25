#include "../decomp.h"

/* calls two initialization helpers in sequence, tail-calling the second */
GAME_FN(0x401da0, CDECLCALL, uint32_t, CardNameFile_StaticInit, (void)) {
    CALL(CardNameFile_Construct);
    return CALL(CardNameFile_RegisterExit);
}
