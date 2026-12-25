#include "../decomp.h"

/* calls an initializer, then tail-calls its continuation and returns its result */
GAME_FN(0x490900, CDECLCALL, uint32_t, sub_490900, (void)) {
    CALL(sub_490910);
    return CALL(sub_490920);
}
