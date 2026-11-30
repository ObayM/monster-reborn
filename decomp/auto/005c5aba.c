#include "../decomp.h"

/* gets a per-thread data pointer, calls a worker with three args plus it, then releases it */
GAME_FN(0x5c5aba, CDECLCALL, uint32_t, sub_5c5aba_5c5aba, (uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t p = CALL_CDECL(0x5cba9f);
    if (p == 0) {
        return 0;
    }
    uint32_t r = CALL_CDECL(0x5cb92f, a, b, c, p);
    CALL_CDECL(0x5caeed, p);
    return r;
}
