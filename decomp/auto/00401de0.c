#include "../decomp.h"

GAME_FN(0x401de0, CDECLCALL, uint32_t, CardIndexFile_StaticInit, (void)) {
    CALL(CardIndexFile_Construct);
    return CALL(CardIndexFile_RegisterExit);
}
