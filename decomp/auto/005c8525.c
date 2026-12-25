#include "../decomp.h"

/* the C runtime's __init_locale time data: rebuild it when the locale says it changed; returns 1 on failure */
GAME_FN(0x5c8525, CDECLCALL, uint32_t, Locale_InitTime, (void)) {
#define OLD_TIME_DATA GAME_VAR(uint32_t, 0xa539f8)
    uint32_t data = 0;
    if (GAME_VAR(uint32_t, 0xa539e8) != 0) {
        data = (uint32_t)CALL(Crt_Calloc, 1, 0xac);
        if (data == 0) return 1;
        if (CALL(Locale_LoadTimeStrings, data) != 0) {
            CALL(Locale_FreeTimeStrings, data);
            CALL(Crt_Free, data);
            return 1;
        }
    }
    GAME_VAR(uint32_t, 0x5f2010) = data ? data : 0x5f2018;
    CALL(Locale_FreeTimeStrings, OLD_TIME_DATA);
    CALL(Crt_Free, OLD_TIME_DATA);
    OLD_TIME_DATA = data;
    return 0;
}
