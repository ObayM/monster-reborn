#include "../decomp.h"

/* sets/queries locale category state (idx 0 parses "LC_XXX=value;..." spec or queries) under a global lock */
GAME_FN(0x5c4668, CDECLCALL, uint32_t, Locale_Configure, (int32_t idx, const char *spec))
{
    char *buf;
    uint32_t result;

    if (idx < 0 || idx > 5)
        return 0;

    buf = (char *)((uint8_t *)guest_frame() + 8);

    CALL(Crt_Lock, 0x13);
    Locale_SetterActive += 1;
    while (GAME_VAR(uint32_t, ADDR(Locale_ReaderCount)) != 0)
        WIN32(Sleep, 1);
    guest_shift(-4);

    if (idx != 0) {
        if (spec != NULL)
            result = CALL(Locale_InstallCategory, (uint32_t)idx, spec);
        else
            result = *(const uint32_t *)(ADDR(Locale_Categories) + (uint32_t)idx * 12);
    } else if (spec == NULL) {
        result = CALL(Locale_BuildCompositeString);
    } else if ((uint8_t)spec[0] == 'L' && (uint8_t)spec[1] == 'C' && (uint8_t)spec[2] == '_') {
        const char *s = spec;
        uint32_t count = 0;

        result = 0;
        for (;;) {
            const char *p, *t, *end;
            uint32_t len, n;
            uint32_t e;
            int32_t id;

            p = (const char *)CALL(Crt_StrFindAny, s, (const char *)ADDR(Locale_EqSemicolonStr));
            if (p == NULL)
                break;
            len = (uint32_t)(p - s);
            if (len == 0)
                break;
            if ((uint8_t)*p == ';')
                break;

            /* the category names: entry id-1 of Locale_Categories, 12 bytes each, name pointer at +8 */
            id = 1;
            e = ADDR(Locale_CategoryRecords);
            for (;;) {
                if (CALL(Crt_StrNCompare, *(const uint32_t *)e, s, len) == 0 &&
                    CALL(Crt_StrLen, *(const uint32_t *)e) == len)
                    break;
                id++;
                e += 12;
                if ((int32_t)e > 0x5f0dac)
                    break;
            }

            t = p + 1;
            n = CALL(Crt_StrSpanNotIn, t, (const char *)ADDR(Locale_SemicolonStr));
            if (n == 0 && (uint8_t)*t != ';')
                break;

            if (id <= 5) {
                CALL(Crt_StrNCopy, buf, t, n);
                buf[n] = '\0';
                if (CALL(Locale_InstallCategory, (uint32_t)id, buf) != 0)
                    count++;
            }

            end = t + n;
            if ((uint8_t)*end == '\0') {
                if (count != 0)
                    result = CALL(Locale_BuildCompositeString);
                break;
            }
            end++;
            if ((uint8_t)*end == '\0') {
                if (count != 0)
                    result = CALL(Locale_BuildCompositeString);
                break;
            }
            s = end;
        }
    } else {
        uint32_t count = 0;
        uint32_t flag = 1;
        uint32_t e;
        int32_t eidx;

        if (CALL(Locale_ResolveName, spec, buf, 0, 0, 0) == 0) {
            result = 0;
        } else {
            eidx = 0;
            e = ADDR(Locale_Categories);
            do {
                if (e != ADDR(Locale_Categories)) {   /* entry 0 is the composite string itself */
                    if (CALL(Crt_StrCmp, buf, *(const uint32_t *)e) == 0) {
                        count++;
                    } else if (CALL(Locale_InstallCategory, (uint32_t)eidx, buf) != 0) {
                        count++;
                    } else {
                        flag = 0;
                    }
                }
                e += 12;
                eidx++;
            } while ((int32_t)e <= 0x5f0db0);

            if (flag != 0) {
                result = CALL(Locale_BuildCompositeString);
                CALL(Crt_Free, GAME_VAR(uint32_t, ADDR(Locale_Categories)));
                GAME_VAR(uint32_t, ADDR(Locale_Categories)) = 0;
            } else if (count != 0) {
                result = CALL(Locale_BuildCompositeString);
            } else {
                result = 0;
            }
        }
    }

    CALL(Crt_Unlock, 0x13);
    Locale_SetterActive -= 1;
    return result;
}
