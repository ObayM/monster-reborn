#include "../decomp.h"

/* tail-calls GameFile_Destruct with this = CardSort_File */
GAME_FN(0x401e90, CDECLCALL, uint32_t, CardSortFile_Destroy, (void)) {
    return CALL(GameFile_Destruct, (void *)0x5f2518);
}
