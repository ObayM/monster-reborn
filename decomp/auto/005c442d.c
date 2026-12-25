#include "../decomp.h"

/* wcstombs, taking the locale lock when a locale change is in progress */
GAME_FN(0x5c442d, CDECLCALL, uint32_t, String_WcstombsThreadSafe, (char *dest, const uint16_t *src, uint32_t count)) {
    WIN32(InterlockedIncrement, ADDR(Locale_ReaderCount));
    int locked = 0;
    if (Locale_SetterActive != 0) {
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));
        CALL(Crt_Lock, 0x13);
        locked = 1;
    }
    uint32_t result = CALL(String_Wcstombs, dest, src, count);
    if (locked) {
        CALL(Crt_Unlock, 0x13);
    } else {
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));
    }
    return result;
}
