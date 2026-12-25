#include "../decomp.h"

/* clears global state, then tail-calls the next routine */
GAME_FN(0x4966c0, CDECLCALL, uint32_t, sub_4966c0, (void)) {
    CALL(ClearGlobalState_4966d0);
    return CALL(sub_4966e0);
}
