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
        CALL(CrtLock_5c646e, 0x13);
        locked = 1;
    } else {
        locked = 0;
    }

    /* both keep the upper bytes tolower gave back, like the original's registers */
    uint32_t w1 = 0, w2 = 0xff;
    while ((uint8_t)w2 != 0) {
        w2 = (w2 & ~0xffu) | *s2++;
        w1 = (w1 & ~0xffu) | *s1++;
        if ((uint8_t)w1 == (uint8_t)w2) continue;
        w1 = CALL(CRT_ToLower_5c4202, w1);
        w2 = CALL(CRT_ToLower_5c4202, w2);
        if ((uint8_t)w1 == (uint8_t)w2) continue;
        w2 = (uint8_t)w1 < (uint8_t)w2 ? 0xffffffffu : 1;
        break;
    }
    res = (int32_t)w2;

    if (locked == 0) {
        GAME_VAR(int32_t, 0xa5994c) -= 1;
    } else {
        CALL(LeaveCriticalSectionByIndex_5c64cf, 0x13);
    }
    return res;
}
