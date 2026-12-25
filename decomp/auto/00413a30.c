#include "../decomp.h"

/* counts the steps needed to advance an iterator (advanced via DwordMap_Next) until it equals the end value */
GAME_FN(0x413a30, CDECLCALL, void, DwordMap_Distance, (uint32_t first, uint32_t last, int32_t *count)) {
    uint32_t it = first;
    while (it != last) {
        *count = *count + 1;
        CALL(DwordMap_Next, &it);
    }
}
