#include "../decomp.h"

/* move-assign a range of 8-byte {flag, owner ptr} elements from [first,last) to dest; returns dest end */
GAME_FN(0x479750, CDECLCALL, char *, Vector8_MoveObjects, (char *first, char *last, char *dest)) {
    if (first == last) {
        return dest;
    }
    do {
        if (dest != first) {
            uint32_t *owner = FIELD(uint32_t *, dest, 4);
            if (owner == FIELD(uint32_t *, first, 4)) {
                *dest = *first;
                *first = 0;
            } else {
                if (*dest != 0 && owner != 0) {
                    CALL_THIS(((uint32_t *)*owner)[0], owner, 1);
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
