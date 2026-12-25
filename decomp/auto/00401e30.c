#include "../decomp.h"

/* tail-calls GameFile_Construct on the global card description file */
GAME_FN(0x401e30, CDECLCALL, uint32_t, CardDescFile_Construct, (void)) {
    return CALL(GameFile_Construct, ADDR(CardDesc_File));
}
