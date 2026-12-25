#include "../decomp.h"

/* calls 0x548110, then tail-calls 0x548120 and returns its result */
GAME_FN(0x548100, CDECLCALL, uint32_t, sub_548100, (void)) {
    CALL(sub_548110);
    return CALL(sub_548120);
}
