#include "../decomp.h"

/* Reads the save back in, then reinitializes the computer's level from it. */
GAME_FN(0x4834a0, CDECLCALL, uint32_t, Save_Reload, (void)) {
    uint32_t result = CALL(SaveFile_Load, SaveFile_Instance);
    CALL(Level_Init);
    return result;
}
