#include "../decomp.h"

/* time()-like: gets the local time as a time_t, caching the daylight-saving flag while the system time is unchanged */
typedef struct {
    uint16_t year, month, day_of_week, day, hour, minute, second, millis;
} SystemTime;

typedef struct {
    uint32_t bias;
    uint16_t standard_name[32];
    SystemTime standard_date;
    int32_t standard_bias;
    uint16_t daylight_name[32];
    SystemTime daylight_date;
    int32_t daylight_bias;
} TimeZoneInformation;

GAME_FN(0x5c40b7, CDECLCALL, uint32_t, Time_GetLocal, (uint32_t *out)) {
    SystemTime local, system;
    SystemTime *cached = &GAME_VAR(SystemTime, 0xa53900);
    uint32_t dst;
    uint32_t result;

    WIN32(GetLocalTime, &local);
    WIN32(GetSystemTime, &system);

    if (system.minute == cached->minute && system.hour == cached->hour &&
        system.day == cached->day && system.month == cached->month && system.year == cached->year) {
        dst = GAME_VAR(uint32_t, 0xa538f8);
    } else {
        TimeZoneInformation zone;
        uint32_t kind = WIN32(GetTimeZoneInformation, &zone);
        if (kind == 0xffffffff) {
            dst = 0xffffffff;
        } else if (kind == 2 && zone.daylight_date.month != 0 && zone.daylight_bias != 0) {
            dst = 1;
        } else {
            dst = 0;
        }
        ((uint32_t *)cached)[0] = ((uint32_t *)&system)[0];
        ((uint32_t *)cached)[1] = ((uint32_t *)&system)[1];
        ((uint32_t *)cached)[2] = ((uint32_t *)&system)[2];
        ((uint32_t *)cached)[3] = ((uint32_t *)&system)[3];
        GAME_VAR(uint32_t, 0xa538f8) = dst;
    }

    result = CALL(Time_LocalToTimeT, local.year, local.month, local.day, local.hour, local.minute, local.second, dst);
    if (out) {
        *out = result;
    }
    return result;
}
