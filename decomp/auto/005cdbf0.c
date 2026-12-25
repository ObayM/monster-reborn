#include "../decomp.h"

/* the C library's strnicmp */
GAME_FN(0x5cdbf0, CDECLCALL, int, strnicmp_5cdbf0, (const uint8_t *a, const uint8_t *b, int count)) {
    if (!count) return 0;
    uint32_t x, y;
    if (!GAME_VAR(uint32_t, 0xa539dc)) {   /* no language set: only A to Z have two forms */
        do {
            x = *a, y = *b;
            if (!x || !y) break;
            a++, b++;
            if (x >= 'A' && x <= 'Z') x += 0x20;
            if (y >= 'A' && y <= 'Z') y += 0x20;
        } while (x == y && --count);
        return x == y ? 0 : x < y ? -1 : 1;
    }

    int locked = 0;
    GAME_VAR(int, 0xa5994c)++;
    if (GAME_VAR(int, 0xa59948) > 0) {
        GAME_VAR(int, 0xa5994c)--;
        CALL(CrtLock_5c646e, 0x13);
        locked = 1;
    }
    do {
        x = *a, y = *b;
        if (!x || !y) break;
        a++, b++;
        y = CALL(CRT_ToLower_5c4202, y);
        x = CALL(CRT_ToLower_5c4202, x);
    } while (x == y && --count);
    if (locked) CALL(LeaveCriticalSectionByIndex_5c64cf, 0x13);
    else GAME_VAR(int, 0xa5994c)--;
    return x == y ? 0 : x < y ? -1 : 1;
}
