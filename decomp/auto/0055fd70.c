#include "../decomp.h"

/* advance iterator `first` until it equals `last`, incrementing *count each step */
GAME_FN(0x55fd70, CDECLCALL, void, SoundSet_Distance, (uint32_t first, uint32_t last, int32_t *count)) {
    if (first == last) {
        return;
    }
    do {
        *count = *count + 1;
        CALL(SoundSetIterator_Increment, &first);
    } while (first != last);
}
