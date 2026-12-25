#include "../decomp.h"

/* counts the entries between two tree iterators and returns the last node reached */
GAME_FN(0x458de0, CDECLCALL, uint32_t, Map_CountRange, (uint32_t begin, uint32_t end, uint32_t *count)) {
    uint32_t node = begin;
    while (begin != end) {
        *count += 1;
        node = CALL(DwordMap_Next, &begin);
    }
    return node;
}
