#include "../decomp.h"

/* CRT toupper: ASCII fast path when no locale is set, otherwise locked call to the locale-aware version */
GAME_FN(0x5c517f, CDECLCALL, int32_t, Crt_ToUpper, (int32_t c)) {
    uint32_t locked = 0;
    if (GAME_VAR(int32_t, ADDR(Locale_CtypeId)) == 0) {
        if (c >= 0x61 && c <= 0x7a) {
            return c - 0x20;
        }
        return c;
    }
    WIN32(InterlockedIncrement, 0xa5994c);
    if (GAME_VAR(int32_t, ADDR(Locale_SetterActive)) != 0) {
        WIN32(InterlockedDecrement, 0xa5994c);
        CALL(Crt_Lock, 0x13);
        locked = 1;
    }
    c = (int32_t)CALL(Crt_ToUpperLocale, c);
    if (locked) {
        CALL(Crt_Unlock, 0x13);
    } else {
        WIN32(InterlockedDecrement, 0xa5994c);
    }
    return c;
}
