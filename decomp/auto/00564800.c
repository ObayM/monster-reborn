#include "../decomp.h"

GAME_FN(0x564800, CDECLCALL, uint32_t *, Vector_CopyDwords, (uint32_t *first, uint32_t *last, uint32_t *dest)) {
    if (first == last)
        return dest;
    while (first != last) {
        *dest = *first;
        first++;
        dest++;
    }
    return dest;
}
