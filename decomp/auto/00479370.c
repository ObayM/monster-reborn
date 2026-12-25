#include "../decomp.h"

typedef struct Entry_479370 {
    char flag;          /* 0x00 */
    uint32_t value;     /* 0x04 */
} Entry_479370;
_Static_assert(offsetof(Entry_479370, value) == 4, "Entry_479370");

/* moves/merges an array of 8-byte entries into another buffer of the same length */
GAME_FN(0x479370, CDECLCALL, Entry_479370 *, Vector8_MoveArrays, (Entry_479370 *first, Entry_479370 *end, Entry_479370 *dst)) {
    for (; first != end; first++, dst++) {
        if (dst != first) {
            if (dst->value == first->value) {
                dst->flag = first->flag;
                first->flag = 0;
            } else {
                if (dst->flag != 0)
                    CALL(Mem_Free, dst->value);
                dst->flag = first->flag;
                first->flag = 0;
                dst->value = first->value;
            }
        }
    }
    return dst;
}
