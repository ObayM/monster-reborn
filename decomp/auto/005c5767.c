#include "../decomp.h"

/* CRT-style locked wrapper: lock(arg), call worker(arg, a, b), unlock(arg) */
GAME_FN(0x5c5767, CDECLCALL, uint32_t, Crt_FSeek, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t r;
    CALL(CRT_LockFile, p1);
    r = CALL(Crt_FSeekLocked, p1, p2, p3);
    CALL(CRT_UnlockFile, p1);
    return r;
}
