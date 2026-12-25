#include "../decomp.h"

/* tail-calls GameFile_Destruct on the global card description file */
GAME_FN(0x401e50, CDECLCALL, uint32_t, CardDescFile_Destroy, (void)) {
    return CALL(GameFile_Destruct, &CardDesc_File);
}
