#include "../decomp.h"

/* copies a range of 0x10-byte elements [begin,end) into dest, returning the end of the written range */
GAME_FN(0x479290, STDCALL, uint32_t, CopyRange_479290, (uint32_t begin, uint32_t end, uint32_t dest)) {
    if (begin == end) {
        return dest;
    }
    do {
        CALL(Node_Init_4795f0, dest, begin);
        begin += 0x10;
        dest += 0x10;
    } while (begin != end);
    return dest;
}
