#include "../decomp.h"

/* CRT _tzset: parse the TZ environment string or fall back to GetTimeZoneInformation */
GAME_FN(0x5c9bd6, CDECLCALL, void, Crt_Tzset, (void)) {
    int32_t wflag = 0;
    int32_t neg = 0;
    char *str;
    char *p;
    int32_t n;
    int32_t r;

    CALL(Crt_Lock, 0xc);
    Time_DstEndYear = -1;
    Time_DstStartYear = -1;
    Time_UsesSystemZone = 0;
    str = (char *)CALL(CRT_GetEnv, STR(0x5de5ac, "TZ"));

    if (str == NULL) {
        int32_t v, bias;
        CALL(Crt_Unlock, 0xc);
        r = (int32_t)WIN32(GetTimeZoneInformation, 0xa53a68);
        if (r == -1)
            return;
        v = Time_ZoneInfo * 0x3c;
        bias = GAME_VAR(int32_t, 0xa53abc);
        Time_ZoneSeconds = v;
        Time_UsesSystemZone = 1;
        if (GAME_VAR(uint16_t, 0xa53aae) != 0) {
            Time_ZoneSeconds = v + bias * 0x3c;
        }
        if (GAME_VAR(uint16_t, 0xa53b02) != 0 && GAME_VAR(int32_t, 0xa53b10) != 0) {
            int32_t d = GAME_VAR(int32_t, 0xa53b10) - bias;
            Time_UsesDaylight = 1;
            GAME_VAR(int32_t, ADDR(Time_DaylightBias)) = d * 0x3c;
        } else {
            Time_UsesDaylight = 0;
            GAME_VAR(int32_t, ADDR(Time_DaylightBias)) = 0;
        }
        r = (int32_t)WIN32(WideCharToMultiByte, Locale_CodePage, 0x220,
                              0xa53a6c, 0xffffffff, Time_StandardName, 0x3f, 0, &wflag);
        if (r != 0 && wflag == 0) {
            GAME_VAR(char *, ADDR(Time_StandardName))[0x3f] = 0;
        } else {
            GAME_VAR(char *, ADDR(Time_StandardName))[0] = 0;
        }
        r = (int32_t)WIN32(WideCharToMultiByte, Locale_CodePage, 0x220,
                              0xa53ac0, 0xffffffff, Time_DaylightName, 0x3f, 0, &wflag);
        if (r != 0 && wflag == 0) {
            GAME_VAR(char *, ADDR(Time_DaylightName))[0x3f] = 0;
            return;
        }
        GAME_VAR(char *, ADDR(Time_DaylightName))[0] = 0;
        return;
    }

    if (*str != 0) {
        if (Time_LastZoneText == 0 ||
            (int32_t)CALL(Crt_StrCmp, str, Time_LastZoneText) != 0) {
            char *m;
            CALL(Crt_Free, Time_LastZoneText);
            n = (int32_t)CALL(Crt_StrLen, str);
            m = (char *)CALL(Crt_Malloc, n + 1);
            GAME_VAR(char *, ADDR(Time_LastZoneText)) = m;
            if (m != NULL) {
                CALL(Crt_StrCopy, m, str);
                CALL(Crt_Unlock, 0xc);
                CALL(Crt_StrNCopy, Time_StandardName, str, 3);
                p = str + 3;
                GAME_VAR(char *, ADDR(Time_StandardName))[3] = 0;
                if (*p == '-') {
                    neg = 1;
                    p++;
                }
                n = (int32_t)CALL(Atoi_Parse, p);
                Time_ZoneSeconds = n * 0xe10;
                for (;;) {
                    signed char c = (signed char)*p;
                    if (c == '+' || (c >= '0' && c <= '9'))
                        p++;
                    else
                        break;
                }
                if (*p == ':') {
                    p++;
                    n = (int32_t)CALL(Atoi_Parse, p);
                    Time_ZoneSeconds = Time_ZoneSeconds + n * 0x3c;
                    while ((signed char)*p >= '0' && (signed char)*p <= '9')
                        p++;
                    if (*p == ':') {
                        p++;
                        n = (int32_t)CALL(Atoi_Parse, p);
                        Time_ZoneSeconds = Time_ZoneSeconds + n;
                        while ((signed char)*p >= '0' && (signed char)*p <= '9')
                            p++;
                    }
                }
                if (neg) {
                    Time_ZoneSeconds = -Time_ZoneSeconds;
                }
                n = (int32_t)(signed char)*p;
                Time_UsesDaylight = n;
                if (n != 0) {
                    CALL(Crt_StrNCopy, Time_DaylightName, p, 3);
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
