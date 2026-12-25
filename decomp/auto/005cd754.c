#include "../decomp.h"

/* Counts itself as a user of the locale, and while a locale setter is active takes the CRT lock around CRT_WctombImpl */
GAME_FN(0x5cd754, CDECLCALL, uint32_t, CRT_WctombLocked, (uint32_t out, uint32_t ch)) {
    WIN32(InterlockedIncrement, 0xa5994c);
    uint32_t locked = (Locale_SetterActive != 0);
    if (locked) {
        WIN32(InterlockedDecrement, 0xa5994c);
        CALL(Crt_Lock, 0x13);
    }

    uint32_t result = CALL(CRT_WctombImpl, out, ch);

    if (locked)
        CALL(Crt_Unlock, 0x13);
    else
        WIN32(InterlockedDecrement, 0xa5994c);
    return result;
}
