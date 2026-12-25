#include "../decomp.h"

/* CRT-style time builder (like __loctotime_t): year, month, day, hour, min, sec, dstflag -> time_t, -1 if year out of range */
GAME_FN(0x5c7823, CDECLCALL, int32_t, Time_LocalToTimeT, (int32_t year, int32_t mon, int32_t day, int32_t hour, int32_t min, int32_t sec, int32_t dstflag)) {
    int32_t tm[9];
    int32_t y = year - 0x76c;
    int32_t yday;
    uint32_t t;

    if (y < 0x46 || y > 0x8a) {
        return -1;
    }
    yday = (int32_t)((uint32_t)GAME_VAR(int32_t, ADDR(Time_DaysBeforeMonth) + mon * 4) + (uint32_t)day);
    if ((y & 3) == 0 && mon > 2) {
        yday++;
    }
    CALL(Time_InitTimezoneOnce);
    tm[7] = yday;
    tm[5] = y;
    tm[2] = hour;
    {
        uint32_t days = (uint32_t)y * 0x16d + ((uint32_t)yday + (uint32_t)((y - 1) >> 2));
        uint32_t h = (uint32_t)hour + days * 3 * 8;
        t = h * 0x3c;
        t = (t + (uint32_t)min) * 0x3c;
        t = t + GAME_VAR(uint32_t, ADDR(Time_ZoneSeconds));
    }
    tm[4] = mon - 1;
    t = t + (uint32_t)sec + 0x7c558180u;
    if (dstflag == 1) {
        t += Time_DaylightBias;
    } else if (dstflag == -1 && Time_UsesDaylight != 0) {
        if (CALL(CrtLock_RunLocked, tm) != 0) {
            t += Time_DaylightBias;
        }
    }
    return (int32_t)t;
}
