#include "../decomp.h"

/* tail-calls the method at GameFile_Destruct with this = CardIndex_File */
GAME_FN(0x401e10, CDECLCALL, uint32_t, CardIndexFile_Destroy, (void)) {
    return CALL(GameFile_Destruct, (void *)0x5f2578);
}
