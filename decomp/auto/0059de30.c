#include "../types/duel.h"

GAME_FN(0x59de30, CDECLCALL, uint32_t, Effect_AskCost, (Effect *effect, uint32_t arg)) {
    int32_t index = (int32_t)CALL(Effect_Find, effect->id);
    if (index < 0) {
        return 1;
    }

    uint32_t cost_fn = GAME_VAR(uint32_t, ADDR(Effect_CostFn) + (uint32_t)index * 0x18);
    if (cost_fn == 0) {
        return 1;
    }
    return CALL_CDECL(cost_fn, effect, arg);
}
