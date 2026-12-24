#include "../decomp.h"

typedef struct Entry_479370 {
    char flag;          /* 0x00 */
    uint32_t value;     /* 0x04 */
} Entry_479370;
_Static_assert(offsetof(Entry_479370, value) == 4, "Entry_479370");

/* moves/merges an array of 8-byte entries into another buffer of the same length */
GAME_FN(0x479370, CDECLCALL, Entry_479370 *, MoveEntries_479370, (Entry_479370 *first, Entry_479370 *end, Entry_479370 *dst)) {
    Entry_479370 *src = first;
    Entry_479370 *d = dst;

    if (src == end)
        return dst;

    for (; src != end; src++, d++) {
        if (d != src) {
            uint32_t oldVal = d->value;
            if (oldVal == src->value) {
                d->flag = src->flag;
                src->flag = 0;
            } else {
                if (d->flag != 0)
                    CALL_CDECL(0x54a2d0, oldVal);
                d->flag = src->flag;
                src->flag = 0;
                d->value = src->value;
            }
        }
    }
    return d;
}
