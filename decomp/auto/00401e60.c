#include "../decomp.h"

GAME_FN(0x401e60, CDECLCALL, uint32_t, CardSortFile_StaticInit, (void)) {
    CALL(CardSortFile_Construct);
    return CALL(CardSortFile_RegisterExit);
}
