#include "../types/duel.h"

GAME_FN(0x59de70, CDECLCALL, uint32_t, Effect_AskTarget, (Effect *effect, uint32_t arg)) {
    int32_t index = (int32_t)CALL(Effect_Find, effect->id);
    if (index < 0) {
        return 1;
    }

    uint32_t ask_fn = GAME_VAR(uint32_t, ADDR(Effect_AskFn) + (uint32_t)index * 0x18);
    if (ask_fn == 0) {
        return 1;
    }
    return CALL_CDECL(ask_fn, effect, arg);
}
