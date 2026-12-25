#include "../types/duel.h"

GAME_FN(0x5912b0, CDECLCALL, uint32_t, Run_Spiritualism, (Effect *effect)) {
    if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0) {
        return 0;
    }

    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t target_player = target & 0xff;
    uint32_t target_place_no = (target >> 8) & 0xff;
    uint32_t result = CALL(Place_ReturnToHandBy, effect, target_player, target_place_no);
    return result & 0xffff0000u;
}
