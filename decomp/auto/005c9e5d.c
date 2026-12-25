#include "../decomp.h"

/* runs a CRT-locked operation (locks slot 0xb, calls the worker, unlocks) */
GAME_FN(0x5c9e5d, CDECLCALL, uint32_t, CrtLock_RunLocked, (uint32_t param)) {
    uint32_t result;
    CALL(Crt_Lock, 0xb);
    result = CALL(Time_CheckDstRange, param);
    CALL(Crt_Unlock, 0xb);
    return result;
}
