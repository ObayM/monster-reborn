#include "../decomp.h"

/* one-time init: clears state block, stores param, runs setup; returns 1 on success, 0 otherwise */
GAME_FN(0x5c05a0, CDECLCALL, uint8_t, Sfx_Init, (uint32_t param)) {
    if (Sfx_IsReady != 0) {
        return 0;
    }
    CALL(Mem_Fill32, 0xa53880, 0, 6);
    if (param == 0) {
        CALL(Sfx_Shutdown);
        return 0;
    }
    Sfx_Folder = param;
    if ((uint8_t)CALL(Sfx_LoadAll) == 0) {
        CALL(Sfx_Shutdown);
        return 0;
    }
    GAME_VAR(uint32_t, ADDR(Sfx_Volume)) = 0x7f;
    Sfx_IsReady = 1;
    return 1;
}
