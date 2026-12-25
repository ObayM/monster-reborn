#include "../types/duel.h"

GAME_FN(0x59dd90, CDECLCALL, uint32_t, Effect_CanActivate, (Effect *effect, uint32_t arg2, uint32_t arg3)) {
    int32_t index = (int32_t)CALL(Effect_Find, effect->id);
    if (index < 0) {
        return 0;
    }

    uint32_t condition_fn = GAME_VAR(uint32_t, ADDR(Effect_ConditionFn) + (uint32_t)index * 0x18);
    uint32_t target_fn = GAME_VAR(uint32_t, ADDR(Effect_TargetFn) + (uint32_t)index * 0x18);
    if (condition_fn != 0) {
        int32_t result = (int32_t)CALL_CDECL(condition_fn, effect, arg2, arg3);
        if (result == 0) {
            return 0;
        }
        if (result > 1) {
            return 1;
        }
    }
    if (target_fn == 0) {
        return 1;
    }
    for (int32_t player = 0; player < 2; player++) {
        for (int32_t place = 0; place <= PLACE_FIELD; place++) {
            if (CALL_CDECL(target_fn, effect, TABLE_SPOT(player, place)) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
