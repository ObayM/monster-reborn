#include "../decomp.h"

/* increments a global reference count, optionally locks around a call, then decrements/unlocks */
GAME_FN(0x5ce432, CDECLCALL, uint32_t, Char_ConvertToWideSafe, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t result;
    int locked = 0;

    WIN32(InterlockedIncrement, 0xa5994c);

    if (Locale_SetterActive != 0) {
        WIN32(InterlockedDecrement, 0xa5994c);
        CALL(Crt_Lock, 0x13);
        locked = 1;
    }

    result = CALL(Char_ConvertFirstToWide, param_1, param_2, param_3);

    if (locked != 0) {
        CALL(Crt_Unlock, 0x13);
    } else {
        WIN32(InterlockedDecrement, 0xa5994c);
    }

    return result;
}
