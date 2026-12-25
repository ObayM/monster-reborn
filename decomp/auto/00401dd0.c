#include "../decomp.h"

/* tail-calls the method at GameFile_Destruct with `this` = CardName_File */
GAME_FN(0x401dd0, CDECLCALL, uint32_t, CardNameFile_Destroy, (void)) {
    return CALL(GameFile_Destruct, (void *)0x5f25a8);
}
