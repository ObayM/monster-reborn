#include "../decomp.h"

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
