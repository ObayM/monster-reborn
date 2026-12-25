#include "../decomp.h"

/* calls CardSortFile_Construct, then tail-calls CardSortFile_RegisterExit */
GAME_FN(0x401e60, CDECLCALL, uint32_t, CardSortFile_StaticInit, (void)) {
    CALL(CardSortFile_Construct);
    return CALL(CardSortFile_RegisterExit);
}
