#include "../decomp.h"

/* saves the current object, calls a teardown routine, then returns the saved value */
GAME_FN(0x4834a0, CDECLCALL, uint32_t, Save_Reload, (void)) {
    uint32_t u = CALL(SaveFile_Load, (uint32_t)SaveFile_Instance);
    CALL(Level_Init);
    return u;
}
