#include "../decomp.h"

/* move-assign a range of 8-byte {flag, owner ptr} elements from [first,last) to dest; returns dest end */
GAME_FN(0x479750, CDECLCALL, char *, Range_MoveFlagPtr_479750, (char *first, char *last, char *dest)) {
    if (first == last) {
        return dest;
    }
    do {
        if (dest != first) {
            uint32_t *p = FIELD(uint32_t *, dest, 4);
            if (p == FIELD(uint32_t *, first, 4)) {
                *dest = *first;
                *first = 0;
            } else {
                if (*dest != 0 && p != 0) {
                    CALL_THIS(((uint32_t *)*p)[0], p, 1);
                }
                *dest = *first;
                *first = 0;
                FIELD(uint32_t, dest, 4) = FIELD(uint32_t, first, 4);
            }
        }
        first += 8;
        dest += 8;
    } while (first != last);
    return dest;
}
