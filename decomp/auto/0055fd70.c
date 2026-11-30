#include "../decomp.h"

/* advance iterator `first` until it equals `last`, incrementing *count each step */
GAME_FN(0x55fd70, CDECLCALL, void, Iter_AdvanceCount_55fd70, (uint32_t first, uint32_t last, int32_t *count)) {
    if (first == last) {
        return;
    }
    do {
        *count = *count + 1;
        CALL_THIS(0x55fb20, &first);
    } while (first != last);
}
