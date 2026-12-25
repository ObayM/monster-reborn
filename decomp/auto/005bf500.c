#include "../decomp.h"

/* calls 0x5bf510 with the incoming this pointer, then tail-forwards to 0x5bf530 */
GAME_FN(0x5bf500, THISCALL, uint32_t, sub_5bf500, (void *self)) {
    CALL(sub_5bf510, self);
    return CALL(sub_5bf530);
}
