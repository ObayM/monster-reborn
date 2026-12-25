#include "../decomp.h"

/* Updates the checksum, then saves. */
GAME_FN(0x483490, CDECLCALL, uint32_t, Save_Commit, (void)) {
    CALL(Save_UpdateChecksum);
    return CALL(SaveFile_Save, (uint32_t)SaveFile_Instance);
}
