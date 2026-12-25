#include "../decomp.h"

/* CRT wrapper: bumps a global counter, takes lock 0x13 if the flag is set, calls the worker, then unlocks */
GAME_FN(0x5c442d, CDECLCALL, uint32_t, String_WcstombsThreadSafe, (uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t locked = 0;
    uint32_t ret;
    WIN32(InterlockedIncrement, 0xa5994c);
    if (Locale_SetterActive != 0) {
        WIN32(InterlockedDecrement, 0xa5994c);
        CALL(Crt_Lock, 0x13);
        locked = 1;
    }
    ret = CALL(String_Wcstombs, a, b, c);
    if (locked) {
        CALL(Crt_Unlock, 0x13);
    } else {
        WIN32(InterlockedDecrement, 0xa5994c);
    }
    return ret;
}
