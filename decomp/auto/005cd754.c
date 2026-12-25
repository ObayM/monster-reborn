#include "../decomp.h"

/* increments a global refcount, optionally takes lock 0x13 around the call to wctomb_5cd7ad, then releases */
GAME_FN(0x5cd754, CDECLCALL, uint32_t, sub_5cd754, (uint32_t param_1, uint32_t param_2))
{
    uint32_t locked;
    uint32_t result;

    CALL_STD(GAME_VAR(uint32_t, 0x5da1d4), 0xa5994c);
    locked = (GAME_VAR(uint32_t, 0xa59948) != 0);
    if (locked) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1d8), 0xa5994c);
        CALL(CrtLock_5c646e, 0x13);
    }

    result = CALL(wctomb_5cd7ad, param_1, param_2);

    if (locked) {
        CALL(LeaveCriticalSectionByIndex_5c64cf, 0x13);
    } else {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1d8), 0xa5994c);
    }
    return result;
}
