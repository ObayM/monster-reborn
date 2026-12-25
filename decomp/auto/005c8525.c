#include "../decomp.h"

/* the C runtime's __init_monetary: how the current locale writes money; returns 1 when there's no memory */
GAME_FN(0x5c8525, CDECLCALL, uint32_t, Locale_InitTime, (void)) {
#define OLD GAME_VAR(uint32_t, 0xa539f8)
    uint32_t info = 0;
    if (GAME_VAR(uint32_t, 0xa539e8) != 0) {
        info = CALL(Crt_Calloc, 1, 0xac);
        if (info == 0) return 1;
        if (CALL(Locale_LoadTimeStrings, info) != 0) {
            CALL(Locale_FreeTimeStrings, info);
            CALL(Crt_Free, info);
            return 1;
        }
    }
    GAME_VAR(uint32_t, 0x5f2010) = info ? info : 0x5f2018;
    CALL(Locale_FreeTimeStrings, OLD);
    CALL(Crt_Free, OLD);
    OLD = info;
    return 0;
}
