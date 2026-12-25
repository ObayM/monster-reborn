#include "../types/duel.h"

GAME_FN(0x59deb0, CDECLCALL, uint32_t, Effect_Run, (Effect *effect, uint32_t arg)) {
    int32_t index = (int32_t)CALL(Effect_Find, effect->id);
    if (index < 0) {
        return 0;
    }

    uint32_t run_fn = GAME_VAR(uint32_t, ADDR(Effect_RunFn) + (uint32_t)index * 0x18);
    if (run_fn == 0) {
        return 0;
    }
    return CALL_CDECL(run_fn, effect, arg) & 0xffff;
}
