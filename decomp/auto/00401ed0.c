#include "../decomp.h"

/* tail-calls GameFile_Destruct with this = DialogIndex_File */
GAME_FN(0x401ed0, CDECLCALL, uint32_t, DialogIndexFile_Destroy, (void)) {
    return CALL(GameFile_Destruct, &DialogIndex_File);
}
