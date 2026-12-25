#include "../decomp.h"

/* gets a per-thread data pointer, calls a worker with three args plus it, then releases it */
GAME_FN(0x5c5aba, CDECLCALL, uint32_t, Crt_FOpenShared, (uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t p = CALL(Crt_GetStream);
    if (p == 0) {
        return 0;
    }
    uint32_t r = CALL(Crt_OpenStream, a, b, c, p);
    CALL(CRT_UnlockFile, p);
    return r;
}
