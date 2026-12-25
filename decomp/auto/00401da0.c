#include "../decomp.h"

/* runs the card name file's initialization, tail-calling its exit registration */
GAME_FN(0x401da0, CDECLCALL, uint32_t, CardNameFile_StaticInit, (void)) {
    CALL(CardNameFile_Construct);
    return CALL(CardNameFile_RegisterExit);
}
