#include "../decomp.h"

/* recomputes the daylight-saving start and end dates for the record's year, then checks whether its day and time fall in between */

/* hands a transition rule to Calendar_SetTime, which fills in the Time_Dst* globals */
static void Call5ca02a(uint32_t isdst, uint32_t mode, uint32_t year, uint32_t month, uint32_t week, uint32_t weekday,
                       uint32_t day, uint32_t hour, uint32_t minute, uint32_t second, uint32_t millisecond) {
    CALL(Calendar_SetTime, isdst, mode, year, month, week, weekday, day, hour, minute, second, millisecond);
}

GAME_FN(0x5c9e7e, CDECLCALL, uint32_t, Time_CheckDstRange, (uint8_t *time_fields)) {
    if (Time_UsesDaylight == 0)
        return 0;

    uint32_t year = FIELD(uint32_t, time_fields, 0x14);
    if (year != Time_DstStartYear || year != Time_DstEndYear) {
        if (Time_UsesSystemZone == 0) {
            Call5ca02a(1, 1, year, 4, 1, 0, 0, 2, 0, 0, 0);
            Call5ca02a(0, 1, FIELD(uint32_t, time_fields, 0x14), 10, 5, 0, 0, 2, 0, 0, 0);
        } else {
            /* the two transition dates, laid out like SYSTEMTIME (year, month, weekday, day, hour, minute, second, ms) */
            if (GAME_VAR(uint16_t, 0xa53b00) == 0) {
                Call5ca02a(1, 1, year,
                           GAME_VAR(uint16_t, 0xa53b02),
                           GAME_VAR(uint16_t, 0xa53b06),
                           GAME_VAR(uint16_t, 0xa53b04),
                           0,
                           GAME_VAR(uint16_t, 0xa53b08),
                           GAME_VAR(uint16_t, 0xa53b0a),
                           GAME_VAR(uint16_t, 0xa53b0c),
                           GAME_VAR(uint16_t, 0xa53b0e));
            } else {
                Call5ca02a(1, 0, year,
                           GAME_VAR(uint16_t, 0xa53b02),
                           0, 0,
                           GAME_VAR(uint16_t, 0xa53b06),
                           GAME_VAR(uint16_t, 0xa53b08),
                           GAME_VAR(uint16_t, 0xa53b0a),
                           GAME_VAR(uint16_t, 0xa53b0c),
                           GAME_VAR(uint16_t, 0xa53b0e));
            }
            if (GAME_VAR(uint16_t, 0xa53aac) == 0) {
                Call5ca02a(0, 1, FIELD(uint32_t, time_fields, 0x14),
                           GAME_VAR(uint16_t, 0xa53aae),
                           GAME_VAR(uint16_t, 0xa53ab2),
                           GAME_VAR(uint16_t, 0xa53ab0),
                           0,
                           GAME_VAR(uint16_t, 0xa53ab4),
                           GAME_VAR(uint16_t, 0xa53ab6),
                           GAME_VAR(uint16_t, 0xa53ab8),
                           GAME_VAR(uint16_t, 0xa53aba));
            } else {
                Call5ca02a(0, 0, FIELD(uint32_t, time_fields, 0x14),
                           GAME_VAR(uint16_t, 0xa53aae),
                           0, 0,
                           GAME_VAR(uint16_t, 0xa53ab2),
                           GAME_VAR(uint16_t, 0xa53ab4),
                           GAME_VAR(uint16_t, 0xa53ab6),
                           GAME_VAR(uint16_t, 0xa53ab8),
                           GAME_VAR(uint16_t, 0xa53aba));
            }
        }
    }

    int32_t start_day = Time_DstStartDay;
    int32_t end_day = Time_DstEndDay;
    int32_t day = FIELD(int32_t, time_fields, 0x1c);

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

    uint32_t total_ms = FIELD(uint32_t, time_fields, 0x08);
    total_ms = total_ms * 60;
    total_ms += FIELD(uint32_t, time_fields, 0x04);
    total_ms = total_ms * 60;
    total_ms += FIELD(uint32_t, time_fields, 0x00);
    total_ms = total_ms * 1000;

    if (day == start_day)
        return (int32_t)total_ms >= Time_DstStartMs;
    return (int32_t)total_ms < (int32_t)Time_DstEndMs;
}
