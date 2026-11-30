#include "../decomp.h"

/* _stricmp: case-insensitive string compare, locale-aware path takes the CRT lock */
GAME_FN(0x5cdb20, CDECLCALL, int32_t, StrICmp_5cdb20, (const uint8_t *s1, const uint8_t *s2)) {
    uint8_t c = 0xff;
    uint8_t a, b;
    uint32_t locked;
    int32_t res;

    if (GAME_VAR(int32_t, 0xa539dc) == 0) {
        for (;;) {
            for (;;) {
                if (c == 0) {
                    return 0;
                }
                c = *s2++;
                a = *s1++;
                if (a == c) {
                    continue;
                }
                break;
            }
            {
                uint8_t t = (uint8_t)(c - 0x41);
                t = (uint8_t)(t + ((t < 0x1a) ? 0x20 : 0));
                uint8_t l2 = (uint8_t)(t + 0x41);
                t = (uint8_t)(a - 0x41);
                t = (uint8_t)(t + ((t < 0x1a) ? 0x20 : 0));
                uint8_t l1 = (uint8_t)(t + 0x41);
                if (l1 == l2) {
                    continue;
                }
                return (l1 < l2) ? -1 : 1;
            }
        }
    }

    GAME_VAR(int32_t, 0xa5994c) += 1;
    if (GAME_VAR(int32_t, 0xa59948) > 0) {
        GAME_VAR(int32_t, 0xa5994c) -= 1;
        CALL_CDECL(0x5c646e, 0x13);
        locked = 1;
    } else {
        locked = 0;
    }

    c = 0xff;
    res = 0;
    for (;;) {
        uint32_t e;
        uint8_t r1, r2;
        if (c == 0) {
            res = 0;
            break;
        }
        c = *s2++;
        a = *s1++;
        if (c == a) {
            continue;
        }
        e = CALL_CDECL(0x5c4202, (uint32_t)a);
        r1 = (uint8_t)e;
        e = CALL_CDECL(0x5c4202, (uint32_t)c);
        r2 = (uint8_t)e;
        if (r1 == r2) {
            continue;
        }
        res = (r1 < r2) ? -1 : 1;
        break;
    }

    if (locked == 0) {
        GAME_VAR(int32_t, 0xa5994c) -= 1;
    } else {
        CALL_CDECL(0x5c64cf, 0x13);
    }
    return res;
}
