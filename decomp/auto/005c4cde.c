#include "../decomp.h"

/* CRT-style wrapper: takes a lock (0x13) only if multithreading flag is set, otherwise uses an interlocked counter, then calls the inner function */
GAME_FN(0x5c4cde, CDECLCALL, uint32_t, String_MbstowcsThreadSafe, (uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t locked = 0;
    uint32_t r;
    WIN32(InterlockedIncrement, ADDR(Locale_ReaderCount));
    if (Locale_SetterActive != 0) {
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));
        CALL(Crt_Lock, 0x13);
        locked = 1;
    }
    r = CALL(String_Mbstowcs, a, b, c);
    if (locked) {
        CALL(Crt_Unlock, 0x13);
    } else {
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));
    }
    return r;
}
