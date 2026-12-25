#include "../decomp.h"

/* increments a global reference count, optionally locks around a call, then decrements/unlocks */
GAME_FN(0x5ce432, CDECLCALL, uint32_t, sub_5ce432, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t result;
    int locked = 0;

    CALL_STD(GAME_VAR(uint32_t, 0x5da1d4), 0xa5994c);

    if (GAME_VAR(uint32_t, 0xa59948) != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1d8), 0xa5994c);
        CALL(CrtLock_5c646e, 0x13);
        locked = 1;
    }

    result = CALL(ConvertCharToWide_5ce48f, param_1, param_2, param_3);

    if (locked != 0) {
        CALL(LeaveCriticalSectionByIndex_5c64cf, 0x13);
    } else {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1d8), 0xa5994c);
    }

    return result;
}
