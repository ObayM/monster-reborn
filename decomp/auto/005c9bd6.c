#include "../decomp.h"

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
