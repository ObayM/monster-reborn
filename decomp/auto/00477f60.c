#include "../decomp.h"

/* copies a range of 8-byte elements into a destination buffer, returning the end of the destination */
GAME_FN(0x477f60, STDCALL, uint32_t, Vector8_MoveConstructRange, (uint32_t begin, uint32_t end, uint32_t dst)) {
    if (begin == end) {
        return dst;
    }

    uint32_t cur = begin;
    uint32_t out = dst;
    do {
        CALL(AutoPtr_MoveConstruct, out, cur);
        cur += 8;
        out += 8;
    } while (cur != end);

    return out;
}
