#include "../decomp.h"

/* CRT tolower with the locale lock: ASCII fast path when no locale is set, otherwise the locked locale-aware path */
GAME_FN(0x5c4193, CDECLCALL, int32_t, Crt_ToLower, (int32_t c)) {
    uint32_t locked = 0;
    if (Locale_CtypeId == 0) {
        if (c >= 0x41 && c <= 0x5a) {
            return c + 0x20;
        }
        return c;
    }
    WIN32(InterlockedIncrement, ADDR(Locale_ReaderCount));
    if (Locale_SetterActive != 0) {
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));
        CALL(Crt_Lock, 0x13);
        locked = 1;
    }
    c = (int32_t)CALL(Crt_ToLowerLocale, c);
    if (locked) {
        CALL(Crt_Unlock, 0x13);
    } else {
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));
    }
    return c;
}
