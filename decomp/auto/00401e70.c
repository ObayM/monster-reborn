#include "../decomp.h"

/* tail-calls GameFile_Construct on the global card sort file */
GAME_FN(0x401e70, CDECLCALL, uint32_t, CardSortFile_Construct, (void)) {
    return CALL(GameFile_Construct, ADDR(CardSort_File));
}
