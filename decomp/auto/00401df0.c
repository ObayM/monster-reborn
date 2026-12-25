#include "../decomp.h"

/* tail-calls GameFile_Construct on the global card index file */
GAME_FN(0x401df0, CDECLCALL, uint32_t, CardIndexFile_Construct, (void)) {
    return CALL(GameFile_Construct, ADDR(CardIndex_File));
}
