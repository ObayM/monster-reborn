#include "../decomp.h"

/* calls sub_473340(this), then tail-calls sub_473490 */
GAME_FN(0x473330, THISCALL, uint32_t, sub_473330, (uint32_t self)) {
    CALL(sub_473340, self);
    return CALL(sub_473490);
}
