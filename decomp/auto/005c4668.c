#include "../decomp.h"

/* sets/queries locale category state (idx 0 parses "LC_XXX=value;..." spec or queries) under a global lock */
GAME_FN(0x5c4668, CDECLCALL, uint32_t, Locale_Configure_5c4668, (int32_t idx, const char *spec))
{
    char *buf;
    uint32_t result;

    if (idx < 0 || idx > 5)
        return 0;

    buf = (char *)((uint8_t *)guest_frame() + 8);

    CALL_CDECL(0x5c646e, 0x13);
    GAME_VAR(uint32_t, 0xa59948) += 1;
    while (GAME_VAR(uint32_t, 0xa5994c) != 0)
        CALL_STD(GAME_VAR(uint32_t, 0x5da1ec), 1);
    guest_shift(-4);

    if (idx != 0) {
        if (spec != NULL)
            result = CALL_CDECL(0x5c48ae, (uint32_t)idx, spec);
        else
            result = *(const uint32_t *)(0x5f0d74 + (uint32_t)idx * 12);
    } else if (spec == NULL) {
        result = CALL_CDECL(0x5c49c9);
    } else if ((uint8_t)spec[0] == 0x4c && (uint8_t)spec[1] == 0x43 && (uint8_t)spec[2] == 0x5f) {
        const char *s = spec;
        uint32_t count = 0;

        result = 0;
        for (;;) {
            const char *p, *t, *end;
            uint32_t len, n;
            uint32_t e;
            int32_t id;

            p = (const char *)CALL_CDECL(0x5c9170, s, (const char *)0x5ddd38);
            if (p == NULL)
                break;
            len = (uint32_t)(p - s);
            if (len == 0)
                break;
            if ((uint8_t)*p == 0x3b)
                break;

            id = 1;
            e = 0x5f0d7c;
            for (;;) {
                if (CALL_CDECL(0x5c5e20, *(const uint32_t *)e, s, len) == 0 &&
                    CALL_CDECL(0x5c6070, *(const uint32_t *)e) == len)
                    break;
                id++;
                e += 12;
                if ((int32_t)e > 0x5f0dac)
                    break;
            }

            t = p + 1;
            n = CALL_CDECL(0x5c9130, t, (const char *)0x5ddd34);
            if (n == 0 && (uint8_t)*t != 0x3b)
                break;

            if (id <= 5) {
                CALL_CDECL(0x5c3700, buf, t, n);
                buf[n] = '\0';
                if (CALL_CDECL(0x5c48ae, (uint32_t)id, buf) != 0)
                    count++;
            }

            end = t + n;
            if ((uint8_t)*end == 0) {
                if (count != 0)
                    result = CALL_CDECL(0x5c49c9);
                break;
            }
            end++;
            if ((uint8_t)*end == 0) {
                if (count != 0)
                    result = CALL_CDECL(0x5c49c9);
                break;
            }
            s = end;
        }
    } else {
        uint32_t count = 0;
        uint32_t flag = 1;
        uint32_t e;
        int32_t eidx;

        if (CALL_CDECL(0x5c4a82, spec, buf, 0, 0, 0) == 0) {
            result = 0;
        } else {
            eidx = 0;
            e = 0x5f0d74;
            do {
                if (e != 0x5f0d74) {
                    if (CALL_CDECL(0x5c6f80, buf, *(const uint32_t *)e) == 0) {
                        count++;
                    } else if (CALL_CDECL(0x5c48ae, (uint32_t)eidx, buf) != 0) {
                        count++;
                    } else {
                        flag = 0;
                    }
                }
                e += 12;
                eidx++;
            } while ((int32_t)e <= 0x5f0db0);

            if (flag != 0) {
                result = CALL_CDECL(0x5c49c9);
                CALL_CDECL(0x5c50aa, GAME_VAR(uint32_t, 0x5f0d74));
                GAME_VAR(uint32_t, 0x5f0d74) = 0;
            } else if (count != 0) {
                result = CALL_CDECL(0x5c49c9);
            } else {
                result = 0;
            }
        }
    }

    CALL_CDECL(0x5c64cf, 0x13);
    GAME_VAR(uint32_t, 0xa59948) -= 1;
    return result;
}
