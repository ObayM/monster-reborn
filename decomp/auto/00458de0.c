#include "../decomp.h"

/* counts nodes while advancing a tree iterator from begin until it reaches end */
GAME_FN(0x458de0, CDECLCALL, uint32_t, TreeIter_CountUntil_458de0, (uint32_t begin, uint32_t end, uint32_t *count)) {
    uint32_t eax = begin;
    if (begin != end) {
        do {
            *count = *count + 1;
            eax = CALL_THIS(0x412a60, &begin);
        } while (begin != end);
    }
    return eax;
}
