#include "../decomp.h"

/* CRT _tzset: parse the TZ environment string or fall back to GetTimeZoneInformation */
GAME_FN(0x5c9bd6, CDECLCALL, void, tzset_5c9bd6, (void)) {
    int32_t wflag = 0;
    int32_t neg = 0;
    char *str;
    char *p;
    int32_t n;
    int32_t r;

    CALL(CrtLock_5c646e, 0xc);
    GAME_VAR(int32_t, 0x5f1b98) = -1;
    GAME_VAR(int32_t, 0x5f1b88) = -1;
    GAME_VAR(int32_t, 0xa53a60) = 0;
    str = (char *)CALL(Getenv_5cdcf1, 0x5de5ac);

    if (str == NULL) {
        int32_t v, bias;
        CALL(LeaveCriticalSectionByIndex_5c64cf, 0xc);
        r = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da178), 0xa53a68);
        if (r == -1)
            return;
        v = GAME_VAR(int32_t, 0xa53a68) * 0x3c;
        bias = GAME_VAR(int32_t, 0xa53abc);
        GAME_VAR(int32_t, 0x5f1af0) = v;
        GAME_VAR(int32_t, 0xa53a60) = 1;
        if (GAME_VAR(uint16_t, 0xa53aae) != 0) {
            GAME_VAR(int32_t, 0x5f1af0) = v + bias * 0x3c;
        }
        if (GAME_VAR(uint16_t, 0xa53b02) != 0 && GAME_VAR(int32_t, 0xa53b10) != 0) {
            int32_t d = GAME_VAR(int32_t, 0xa53b10) - bias;
            GAME_VAR(int32_t, 0x5f1af4) = 1;
            GAME_VAR(int32_t, 0x5f1af8) = d * 0x3c;
        } else {
            GAME_VAR(int32_t, 0x5f1af4) = 0;
            GAME_VAR(int32_t, 0x5f1af8) = 0;
        }
        r = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), GAME_VAR(uint32_t, 0xa539ec), 0x220,
                              0xa53a6c, 0xffffffff, GAME_VAR(uint32_t, 0x5f1b7c), 0x3f, 0, &wflag);
        if (r != 0 && wflag == 0) {
            GAME_VAR(char *, 0x5f1b7c)[0x3f] = 0;
        } else {
            GAME_VAR(char *, 0x5f1b7c)[0] = 0;
        }
        r = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), GAME_VAR(uint32_t, 0xa539ec), 0x220,
                              0xa53ac0, 0xffffffff, GAME_VAR(uint32_t, 0x5f1b80), 0x3f, 0, &wflag);
        if (r != 0 && wflag == 0) {
            GAME_VAR(char *, 0x5f1b80)[0x3f] = 0;
            return;
        }
        GAME_VAR(char *, 0x5f1b80)[0] = 0;
        return;
    }

    if (*str != 0) {
        if (GAME_VAR(uint32_t, 0xa53b14) == 0 ||
            (int32_t)CALL(strcmp_5c6f80, str, GAME_VAR(uint32_t, 0xa53b14)) != 0) {
            char *m;
            CALL(CrtFree_5c50aa, GAME_VAR(uint32_t, 0xa53b14));
            n = (int32_t)CALL(strlen_5c6070, str);
            m = (char *)CALL(malloc_5c5b32, n + 1);
            GAME_VAR(char *, 0xa53b14) = m;
            if (m != NULL) {
                CALL(strcpy_5c91b0, m, str);
                CALL(LeaveCriticalSectionByIndex_5c64cf, 0xc);
                CALL(strncpy_5c3700, GAME_VAR(uint32_t, 0x5f1b7c), str, 3);
                p = str + 3;
                GAME_VAR(char *, 0x5f1b7c)[3] = 0;
                if (*p == '-') {
                    neg = 1;
                    p++;
                }
                n = (int32_t)CALL(atoi_5c4345, p);
                GAME_VAR(int32_t, 0x5f1af0) = n * 0xe10;
                for (;;) {
                    signed char c = (signed char)*p;
                    if (c == '+' || (c >= '0' && c <= '9'))
                        p++;
                    else
                        break;
                }
                if (*p == ':') {
                    p++;
                    n = (int32_t)CALL(atoi_5c4345, p);
                    GAME_VAR(int32_t, 0x5f1af0) = GAME_VAR(int32_t, 0x5f1af0) + n * 0x3c;
                    while ((signed char)*p >= '0' && (signed char)*p <= '9')
                        p++;
                    if (*p == ':') {
                        p++;
                        n = (int32_t)CALL(atoi_5c4345, p);
                        GAME_VAR(int32_t, 0x5f1af0) = GAME_VAR(int32_t, 0x5f1af0) + n;
                        while ((signed char)*p >= '0' && (signed char)*p <= '9')
                            p++;
                    }
                }
                if (neg) {
                    GAME_VAR(int32_t, 0x5f1af0) = -GAME_VAR(int32_t, 0x5f1af0);
                }
                n = (int32_t)(signed char)*p;
                GAME_VAR(int32_t, 0x5f1af4) = n;
                if (n != 0) {
                    CALL(strncpy_5c3700, GAME_VAR(uint32_t, 0x5f1b80), p, 3);
                    GAME_VAR(char *, 0x5f1b80)[3] = 0;
                    return;
                }
                GAME_VAR(char *, 0x5f1b80)[0] = 0;
                return;
            }
        }
    }
    CALL(LeaveCriticalSectionByIndex_5c64cf, 0xc);
}
