#include "../decomp.h"

/* the C library's strnicmp */
GAME_FN(0x5cdbf0, CDECLCALL, int, Crt_StrNCompareNoCase, (const uint8_t *a, const uint8_t *b, int count)) {
    if (!count) {
        return 0;
    }
    uint32_t x, y;
    if (!Locale_CtypeId) {   /* no language set: only A to Z have two forms */
        do {
            x = *a;
            y = *b;
            if (!x || !y) {
                break;
            }
            a++;
            b++;
            if (x >= 'A' && x <= 'Z') {
                x += 0x20;
            }
            if (y >= 'A' && y <= 'Z') {
                y += 0x20;
            }
        } while (x == y && --count);
        return x == y ? 0 : x < y ? -1 : 1;
    }

    int locked = 0;
    Locale_ReaderCount++;
    if ((int32_t)Locale_SetterActive > 0) {
        Locale_ReaderCount--;
        CALL(Crt_Lock, 0x13);
        locked = 1;
    }
    do {
        x = *a;
        y = *b;
        if (!x || !y) {
            break;
        }
        a++;
        b++;
        y = CALL(Crt_ToLowerLocale, y);
        x = CALL(Crt_ToLowerLocale, x);
    } while (x == y && --count);
    if (locked) {
        CALL(Crt_Unlock, 0x13);
    } else {
        Locale_ReaderCount--;
    }
    return x == y ? 0 : x < y ? -1 : 1;
}
