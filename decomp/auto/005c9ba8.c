#include "../decomp.h"

/* one-time init guarded by a lock (CRT-style): runs init once */
GAME_FN(0x5c9ba8, CDECLCALL, void, Time_InitTimezoneOnce, (void)) {
    if (Time_ZoneIsSet == 0) {
        CALL(Crt_Lock, 0xb);
        if (Time_ZoneIsSet == 0) {
            CALL(Crt_Tzset);
            Time_ZoneIsSet = Time_ZoneIsSet + 1;
        }
        CALL(Crt_Unlock, 0xb);
    }
}
