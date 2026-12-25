#include "../decomp.h"

/* CRT-style wrapper: takes a lock (0x13) only if a locale change is active, otherwise protects the read with a counter */
GAME_FN(0x5c4cde, CDECLCALL, uint32_t, String_MbstowcsThreadSafe, (uint16_t *dest, const uint8_t *src, uint32_t count)) {
    int locked = 0;
    uint32_t result;
    WIN32(InterlockedIncrement, ADDR(Locale_ReaderCount));
    if (Locale_SetterActive != 0) {
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));
        CALL(Crt_Lock, 0x13);
        locked = 1;
    }
    result = CALL(String_Mbstowcs, dest, src, count);
    if (locked)
        CALL(Crt_Unlock, 0x13);
    else
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));
    return result;
}
