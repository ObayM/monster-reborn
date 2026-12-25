#include "../decomp.h"

/* runs a CRT-locked operation (locks slot 0xb, calls the worker, unlocks) */
GAME_FN(0x5c9e5d, CDECLCALL, uint32_t, CrtLock_RunLocked, (uint32_t param)) {
    uint32_t result;
    CALL(CrtLock_5c646e, 0xb);
    result = CALL(TimeRangeCheck_5c9e7e, param);
    CALL(LeaveCriticalSectionByIndex_5c64cf, 0xb);
    return result;
}
