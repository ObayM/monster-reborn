#include "../decomp.h"

/* Stores one daylight saving transition, given as a TIME_ZONE_INFORMATION style date and time */
GAME_FN(0x5ca02a, CDECLCALL, uint32_t, Calendar_SetTime,
        (int32_t isStart, int32_t weekdayMode, uint32_t year, int32_t month,
         int32_t week, int32_t weekday, int32_t dayOfMonth, int32_t hour,
         int32_t minute, int32_t second, int32_t millisecond))
{
    /* the leap year variant of the days-before-month table sits in front of Time_DaysBeforeMonth */
    int32_t *leapDays = &GAME_VAR(int32_t, ADDR(Time_DstEndMs));
    int32_t day;

    if (weekdayMode == 1) {
        int32_t first = ((year & 3) == 0) ? leapDays[month] : Time_DaysBeforeMonth[month];
        first += 1;
        uint32_t yearDay = year * 365u + (uint32_t)(first + ((int32_t)(year - 1u) >> 2)) - 0x63dbu;
        int32_t rem = (int32_t)yearDay % 7;
        int32_t adj = week * 7 - rem + weekday;

        day = first + adj;
        if (rem < weekday)
            day -= 7;
        if (week == 5) {
            int32_t nextMonthStart = ((year & 3) == 0) ? leapDays[month + 1] : Time_DaysBeforeMonth[month + 1];
            if (day > nextMonthStart)
                day -= 7;
        }
    } else {
        day = ((year & 3) == 0) ? leapDays[month] : Time_DaysBeforeMonth[month];
        day += dayOfMonth;
    }

    if (isStart == 1) {
        Time_DstStartDay = day;
        Time_DstStartYear = (int32_t)year;
        uint32_t ms = ((hour * 60u + minute) * 60u + second) * 1000u + millisecond;
        Time_DstStartMs = ms;
        return ms;
    } else {
        Time_DstEndDay = day;
        uint32_t ms = (hour * 60u + minute) * 60u + Time_DaylightBias + second;
        ms = ms * 1000u + millisecond;
        Time_DstEndMs = ms;
        if ((int32_t)ms < 0) {
            ms += 86400000u;
            day -= 1;
            Time_DstEndMs = ms;
            Time_DstEndDay = day;
        } else if ((int32_t)ms >= 86400000) {
            ms -= 86400000u;
            day += 1;
            Time_DstEndMs = ms;
            Time_DstEndDay = day;
        }
        Time_DstEndYear = (int32_t)year;
        return ms;
    }
}
