#include "../decomp.h"

/* one-time init: clears state block, stores the folder and loads all sounds; 1 on success, 0 otherwise */
GAME_FN(0x5c05a0, CDECLCALL, uint8_t, Sfx_Init, (uint32_t param)) {
    if (Sfx_IsReady) {
        return 0;
    }
    CALL(Mem_Fill32, ADDR(Sfx_Count), 0, 6);
    if (param == 0) {
        CALL(Sfx_Shutdown);
        return 0;
    }
    Sfx_Folder = param;
    if ((uint8_t)CALL(Sfx_LoadAll) == 0) {
        CALL(Sfx_Shutdown);
        return 0;
    }
    Sfx_Volume = 127;
    Sfx_IsReady = 1;
    return 1;
}
