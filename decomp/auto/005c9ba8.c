#include "../decomp.h"

/* one-time init guarded by a lock (CRT-style): runs init once */
GAME_FN(0x5c9ba8, CDECLCALL, void, sub_5c9ba8, (void)) {
    if (GAME_VAR(int32_t, 0xa53b18) == 0) {
        CALL(CrtLock_5c646e, 0xb);
        if (GAME_VAR(int32_t, 0xa53b18) == 0) {
            CALL(tzset_5c9bd6);
            GAME_VAR(int32_t, 0xa53b18) = GAME_VAR(int32_t, 0xa53b18) + 1;
        }
        CALL(LeaveCriticalSectionByIndex_5c64cf, 0xb);
    }
}
