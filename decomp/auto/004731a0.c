#include "../decomp.h"

/* forwards to sub_4869a0 on the incoming this pointer, discarding its result and returning 0 */
GAME_FN(0x4731a0, THISCALL, uint32_t, sub_4731a0, (void *self)) {
    CALL_THIS(0x4869a0, self);
    return 0;
}
