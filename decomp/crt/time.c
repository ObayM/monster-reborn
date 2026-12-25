/* Local time */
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
    SystemTime *cached = &GAME_VAR(SystemTime, ADDR(Time_LocalSystemTime));
    uint32_t dst;
    uint32_t result;

    WIN32(GetLocalTime, &local);
    WIN32(GetSystemTime, &system);

    if (system.minute == cached->minute && system.hour == cached->hour &&
        system.day == cached->day && system.month == cached->month && system.year == cached->year) {
        dst = Time_LocalCached;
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
        Time_LocalCached = dst;
    }

    result = CALL(Time_LocalToTimeT, local.year, local.month, local.day, local.hour, local.minute, local.second, dst);
    if (out) {
        *out = result;
    }
    return result;
}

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

/* one-time init guarded by a lock (CRT-style): runs init once */
GAME_FN(0x5c9ba8, CDECLCALL, void, Time_InitTimezoneOnce, (void)) {
    if (Time_ZoneIsSet == 0) {
        CALL(Crt_Lock, 0xb);
        if (Time_ZoneIsSet == 0) {
            CALL(Crt_Tzset);
            Time_ZoneIsSet++;
        }
        CALL(Crt_Unlock, 0xb);
    }
}

/* CRT _tzset: parse the TZ environment string or fall back to GetTimeZoneInformation */
GAME_FN(0x5c9bd6, CDECLCALL, void, Crt_Tzset, (void)) {
    int32_t used_default = 0;
    int32_t negative = 0;
    char *tz;
    char *pos;
    int32_t value;
    int32_t result;

    CALL(Crt_Lock, 0xc);
    Time_DstEndYear = -1;
    Time_DstStartYear = -1;
    Time_UsesSystemZone = 0;
    tz = (char *)CALL(CRT_GetEnv, STR(0x5de5ac, "TZ"));

    if (tz == NULL) {
        int32_t bias_seconds, standard_bias;
        /* the system's zone: GetTimeZoneInformation fills a TIME_ZONE_INFORMATION in at Time_ZoneInfo
         * (0x54 standard bias, 0x46 standard date month, 0x9a daylight date month, 0xa8 daylight bias) */
        CALL(Crt_Unlock, 0xc);
        result = (int32_t)WIN32(GetTimeZoneInformation, ADDR(Time_ZoneInfo));
        if (result == -1)
            return;
        bias_seconds = Time_ZoneInfo * 60;
        standard_bias = FIELD(int32_t, &Time_ZoneInfo, 0x54);
        Time_ZoneSeconds = bias_seconds;
        Time_UsesSystemZone = 1;
        if (FIELD(uint16_t, &Time_ZoneInfo, 0x46) != 0)
            Time_ZoneSeconds = bias_seconds + standard_bias * 60;
        if (FIELD(uint16_t, &Time_ZoneInfo, 0x9a) != 0 && FIELD(int32_t, &Time_ZoneInfo, 0xa8) != 0) {
            int32_t bias = FIELD(int32_t, &Time_ZoneInfo, 0xa8) - standard_bias;
            Time_UsesDaylight = 1;
            Time_DaylightBias = bias * 60;
        } else {
            Time_UsesDaylight = 0;
            Time_DaylightBias = 0;
        }
        result = (int32_t)WIN32(WideCharToMultiByte, Locale_CodePage, 0x220,
                                ADDR(Time_ZoneInfo) + 4, 0xffffffff, Time_StandardName, 63, 0, &used_default);
        if (result != 0 && used_default == 0)
            GAME_VAR(char *, ADDR(Time_StandardName))[0x3f] = 0;
        else
            GAME_VAR(char *, ADDR(Time_StandardName))[0] = 0;
        result = (int32_t)WIN32(WideCharToMultiByte, Locale_CodePage, 0x220,
                                ADDR(Time_ZoneInfo) + 0x58, 0xffffffff, Time_DaylightName, 63, 0, &used_default);
        if (result != 0 && used_default == 0) {
            GAME_VAR(char *, ADDR(Time_DaylightName))[0x3f] = 0;
            return;
        }
        GAME_VAR(char *, ADDR(Time_DaylightName))[0] = 0;
        return;
    }

    if (*tz != 0) {
        if (Time_LastZoneText == 0 ||
            (int32_t)CALL(Crt_StrCmp, tz, Time_LastZoneText) != 0) {
            char *copy;
            CALL(Crt_Free, Time_LastZoneText);
            value = (int32_t)CALL(Crt_StrLen, tz);
            copy = (char *)CALL(Crt_Malloc, value + 1);
            GAME_VAR(char *, ADDR(Time_LastZoneText)) = copy;
            if (copy != NULL) {
                CALL(Crt_StrCopy, copy, tz);
                CALL(Crt_Unlock, 0xc);
                CALL(Crt_StrNCopy, Time_StandardName, tz, 3);
                pos = tz + 3;
                GAME_VAR(char *, ADDR(Time_StandardName))[3] = 0;
                if (*pos == '-') {
                    negative = 1;
                    pos++;
                }
                value = (int32_t)CALL(Atoi_Parse, pos);
                Time_ZoneSeconds = value * 3600;
                for (;;) {
                    signed char c = (signed char)*pos;
                    if (c == '+' || (c >= '0' && c <= '9'))
                        pos++;
                    else
                        break;
                }
                if (*pos == ':') {
                    pos++;
                    value = (int32_t)CALL(Atoi_Parse, pos);
                    Time_ZoneSeconds = Time_ZoneSeconds + value * 60;
                    while ((signed char)*pos >= '0' && (signed char)*pos <= '9')
                        pos++;
                    if (*pos == ':') {
                        pos++;
                        value = (int32_t)CALL(Atoi_Parse, pos);
                        Time_ZoneSeconds = Time_ZoneSeconds + value;
                        while ((signed char)*pos >= '0' && (signed char)*pos <= '9')
                            pos++;
                    }
                }
                if (negative)
                    Time_ZoneSeconds = -Time_ZoneSeconds;
                value = (int32_t)(signed char)*pos;
                Time_UsesDaylight = value;
                if (value != 0) {
                    CALL(Crt_StrNCopy, Time_DaylightName, pos, 3);
                    GAME_VAR(char *, ADDR(Time_DaylightName))[3] = 0;
                    return;
                }
                GAME_VAR(char *, ADDR(Time_DaylightName))[0] = 0;
                return;
            }
        }
    }
    CALL(Crt_Unlock, 0xc);
}

/* runs a CRT-locked operation (locks slot 0xb, calls the worker, unlocks) */
GAME_FN(0x5c9e5d, CDECLCALL, uint32_t, CrtLock_RunLocked, (uint8_t *record)) {
    CALL(Crt_Lock, 0xb);
    uint32_t result = CALL(Time_CheckDstRange, record);
    CALL(Crt_Unlock, 0xb);
    return result;
}

/* the fields of a time record this function looks at; the gaps are not used here */
typedef struct {
    uint32_t hour;      /* 0x00 */
    uint32_t minute;    /* 0x04 */
    uint32_t second;    /* 0x08 */
    uint32_t pad_0c;
    uint32_t pad_10;
    uint32_t year;      /* 0x14 */
    uint32_t pad_18;
    uint32_t day;       /* 0x1c */
} RecordTime;

/* one daylight-saving transition rule, laid out like SYSTEMTIME; year 0 means a week-in-month rule */
typedef struct {
    uint16_t year;
    uint16_t month;
    uint16_t weekday;
    uint16_t day;       /* day of the month, or which week when year is 0 */
    uint16_t hour;
    uint16_t minute;
    uint16_t second;
    uint16_t millisecond;
} TransitionRule;

/* hands a transition rule to Calendar_SetTime, which fills in the Time_Dst globals */
static void SetDstTransition(uint32_t isdst, uint32_t mode, uint32_t year, uint32_t month, uint32_t week, uint32_t weekday,
                             uint32_t day, uint32_t hour, uint32_t minute, uint32_t second, uint32_t millisecond) {
    CALL(Calendar_SetTime, isdst, mode, year, month, week, weekday, day, hour, minute, second, millisecond);
}

/* recomputes the daylight-saving start and end dates for the record's year, then checks whether its day and time fall in between */
GAME_FN(0x5c9e7e, CDECLCALL, uint32_t, Time_CheckDstRange, (RecordTime *time)) {
    if (Time_UsesDaylight == 0)
        return 0;

    uint32_t year = time->year;
    if (year != Time_DstStartYear || year != Time_DstEndYear) {
        if (Time_UsesSystemZone == 0) {
            SetDstTransition(1, 1, year, 4, 1, 0, 0, 2, 0, 0, 0);
            SetDstTransition(0, 1, time->year, 10, 5, 0, 0, 2, 0, 0, 0);
        } else {
            /* the start rule sits as raw words just below the named Time_DstStart and Time_DstEnd fields */
            if (GAME_VAR(uint16_t, 0xa53b00) == 0) {
                SetDstTransition(1, 1, year,
                                 GAME_VAR(uint16_t, 0xa53b02),
                                 Time_DstStartHour,
                                 GAME_VAR(uint16_t, 0xa53b04),
                                 0,
                                 Time_DstStartMinute,
                                 Time_DstEndMonth,
                                 Time_DstEndDayRule,
                                 Time_DstEndHour);
            } else {
                SetDstTransition(1, 0, year,
                                 GAME_VAR(uint16_t, 0xa53b02),
                                 0, 0,
                                 Time_DstStartHour,
                                 Time_DstStartMinute,
                                 Time_DstEndMonth,
                                 Time_DstEndDayRule,
                                 Time_DstEndHour);
            }

            TransitionRule *end_rule = &GAME_VAR(TransitionRule, 0xa53aac);
            if (end_rule->year == 0) {
                SetDstTransition(0, 1, time->year, end_rule->month, end_rule->day, end_rule->weekday, 0,
                                 end_rule->hour, end_rule->minute, end_rule->second, end_rule->millisecond);
            } else {
                SetDstTransition(0, 0, time->year, end_rule->month, 0, 0,
                                 end_rule->day, end_rule->hour, end_rule->minute, end_rule->second,
                                 end_rule->millisecond);
            }
        }
    }

    int32_t start_day = Time_DstStartDay;
    int32_t end_day = Time_DstEndDay;
    int32_t day = (int32_t)time->day;

    if (start_day < end_day) {
        if (day < start_day || day > end_day)
            return 0;
        if (day > start_day && day < end_day)
            return 1;
    } else {
        if (day < end_day || day > start_day)
            return 1;
        if (day > end_day && day < start_day)
            return 0;
    }

    uint32_t total_ms = time->second;
    total_ms = total_ms * 60 + time->minute;
    total_ms = total_ms * 60 + time->hour;
    total_ms = total_ms * 1000;

    if (day == start_day)
        return (int32_t)total_ms >= Time_DstStartMs;
    return (int32_t)total_ms < (int32_t)Time_DstEndMs;
}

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
