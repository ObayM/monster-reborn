#include "../decomp.h"

/* copy-assign a range of 16-byte list-node elements from [first,last) into dest; returns dest end */
GAME_FN(0x4793d0, CDECLCALL, int *, NodeRange_Copy_4793d0, (int *first, int *last, int *dest)) {
    if (first == last) {
        return dest;
    }
    do {
        if (dest != first) {
            CALL_THIS(((uint32_t *)*(uint32_t *)dest)[1], dest);
            if (first[2] != 0) {
                dest[2] = (int)first;
                dest[3] = first[3];
                FIELD(int *, (int *)first[3], 8) = dest;
                first[3] = (int)dest;
            }
            dest[1] = first[1];
        }
        first += 4;
        dest += 4;
    } while (first != last);
    return dest;
}
