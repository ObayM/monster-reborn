#include "../decomp.h"

/* calls an initializer, then passes its result to another routine */
GAME_FN(0x5a0140, CDECLCALL, uint32_t, sub_5a0140, (void)) {
    uint32_t u = CALL(sub_5beeb0);
    return CALL(sub_5a0150, u);
}
