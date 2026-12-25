#include "../decomp.h"

/* steps from first to last, adding one to *count per step */
GAME_FN(0x55fd70, CDECLCALL, void, SoundSet_Distance, (uint32_t first, uint32_t last, int32_t *count)) {
    if (first == last) {
        return;
    }
    do {
        ++*count;
        CALL(SoundSetIterator_Increment, &first);
    } while (first != last);
}
