#include "../decomp.h"

/* locks around a stream operation (CRT-style lock/unlock wrapper) */
GAME_FN(0x5c5820, CDECLCALL, uint32_t, Crt_FTell, (uint32_t arg)) {
    uint32_t r;
    CALL(CRT_LockFile, arg);
    r = CALL(Crt_FTellLocked, arg);
    CALL(CRT_UnlockFile, arg);
    return r;
}
