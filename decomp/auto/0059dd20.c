#include "../types/duel.h"

GAME_FN(0x59dd20, CDECLCALL, int32_t, Effect_CountTargetsOf, (Effect *effect, uint32_t sel)) {
    int32_t index = (int32_t)CALL(Effect_Find, effect->id);
    if (index < 0) {
        return 0;
    }

    uint32_t target_fn = GAME_VAR(uint32_t, ADDR(Effect_TargetFn) + (uint32_t)index * 0x18);
    if (target_fn == 0) {
        return 0;
    }

    int32_t count = 0;
    uint32_t low = sel & 0xff;
    for (uint32_t place = 0; place <= PLACE_FIELD; place++) {
        if (CALL_CDECL(target_fn, effect, TABLE_SPOT(low, place)) != 0) {
            count++;
        }
    }
    return count;
}
