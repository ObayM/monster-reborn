#include "../decomp.h"

/* tail-calls GameFile_Destruct on the global card index file */
GAME_FN(0x401e10, CDECLCALL, uint32_t, CardIndexFile_Destroy, (void)) {
    return CALL(GameFile_Destruct, &CardIndex_File);
}
