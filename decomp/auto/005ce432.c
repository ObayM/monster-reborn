#include "../decomp.h"

/* increments a global reference count, optionally locks around a call, then decrements/unlocks */
GAME_FN(0x5ce432, CDECLCALL, uint32_t, Char_ConvertToWideSafe, (uint16_t *out, const uint8_t *in, uint32_t inLen)) {
    WIN32(InterlockedIncrement, ADDR(Locale_ReaderCount));

    int locked = 0;
    if (Locale_SetterActive != 0) {
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));
        CALL(Crt_Lock, 0x13);
        locked = 1;
    }

    uint32_t result = CALL(Char_ConvertFirstToWide, out, in, inLen);

    if (locked)
        CALL(Crt_Unlock, 0x13);
    else
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));

    return result;
}
