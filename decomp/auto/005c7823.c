#include "../decomp.h"

typedef struct CrtTime {
    int32_t second;             /* 0x00 */
    int32_t minute;             /* 0x04 */
    int32_t hour;               /* 0x08 */
    int32_t day_of_month;       /* 0x0c */
    int32_t month;              /* 0x10 */
    int32_t year;               /* 0x14  since 1900 */
    int32_t day_of_week;        /* 0x18 */
    int32_t day_of_year;        /* 0x1c */
    int32_t daylight;           /* 0x20 */
} CrtTime;

/* Turns a local date and time into seconds since 1970, -1 when the year is out of range. */
GAME_FN(0x5c7823, CDECLCALL, int32_t, Time_LocalToTimeT,
        (int32_t year, int32_t month, int32_t day, int32_t hour, int32_t minute, int32_t second, int32_t daylight)) {
    CrtTime time;
    int32_t since_1900 = year - 1900;

    if (since_1900 < 70 || since_1900 > 138) {
        return -1;
    }
    int32_t day_of_year = (int32_t)((uint32_t)Time_DaysBeforeMonth[month] + (uint32_t)day);
    if ((since_1900 & 3) == 0 && month > 2) {
        day_of_year++;
    }
    CALL(Time_InitTimezoneOnce);
    time.day_of_year = day_of_year;
    time.year = since_1900;
    time.hour = hour;
    uint32_t days = (uint32_t)since_1900 * 365 + ((uint32_t)day_of_year + (uint32_t)((since_1900 - 1) >> 2));
    uint32_t hours = (uint32_t)hour + days * 3 * 8;
    uint32_t seconds = hours * 60;
    seconds = (seconds + (uint32_t)minute) * 60;
    seconds = seconds + (uint32_t)Time_ZoneSeconds;
    time.month = month - 1;
    seconds = seconds + (uint32_t)second + 0x7c558180;
    if (daylight == 1) {
        seconds += Time_DaylightBias;
    } else if (daylight == -1 && Time_UsesDaylight != 0) {
        if (CALL(CrtLock_RunLocked, &time) != 0) {
            seconds += Time_DaylightBias;
        }
    }
    return (int32_t)seconds;
}
