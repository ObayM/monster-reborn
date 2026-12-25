#include "../decomp.h"

/* increments a global refcount, optionally takes lock 0x13 around the call to CRT_WctombImpl, then releases */
GAME_FN(0x5cd754, CDECLCALL, uint32_t, CRT_WctombLocked, (uint32_t param_1, uint32_t param_2))
{
    uint32_t locked;
    uint32_t result;

    WIN32(InterlockedIncrement, 0xa5994c);
    locked = (Locale_SetterActive != 0);
    if (locked) {
        WIN32(InterlockedDecrement, 0xa5994c);
        CALL(Crt_Lock, 0x13);
    }

    result = CALL(CRT_WctombImpl, param_1, param_2);

    if (locked) {
        CALL(Crt_Unlock, 0x13);
    } else {
        WIN32(InterlockedDecrement, 0xa5994c);
    }
    return result;
}
