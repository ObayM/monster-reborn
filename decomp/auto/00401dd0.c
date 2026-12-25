#include "../decomp.h"

/* tail-calls GameFile_Destruct on the global card name file */
GAME_FN(0x401dd0, CDECLCALL, uint32_t, CardNameFile_Destroy, (void)) {
    return CALL(GameFile_Destruct, &CardName_File);
}
