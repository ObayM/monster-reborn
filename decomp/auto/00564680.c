#include "../decomp.h"

/* thunk: forwards its single argument to sub_5604d0 */
GAME_FN(0x564680, STDCALL, uint32_t, sub_564680, (uint32_t param_1)) {
    return CALL(SkipSpace_5604d0, param_1);
}
