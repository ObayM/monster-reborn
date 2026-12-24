#include "../decomp.h"

/* runs a CRT-locked operation (locks slot 0xb, calls the worker, unlocks) */
GAME_FN(0x5c9e5d, CDECLCALL, uint32_t, CrtLock_RunLocked_5c9e5d, (uint32_t param)) {
    uint32_t result;
    CALL_CDECL(0x5c646e, 0xb);
    result = CALL_CDECL(0x5c9e7e, param);
    CALL_CDECL(0x5c64cf, 0xb);
    return result;
}
