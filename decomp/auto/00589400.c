#include "../types/duel.h"

/* Enemy Controller: switches the target monster's battle position */
GAME_FN(0x589400, CDECLCALL, uint16_t, Run_EnemyController, (uint32_t effect_word)) {
    Effect *effect = (Effect *)effect_word;
    if (effect->negated) {
        return 0;
    }
    if (CALL(Effect_TargetIsThere, effect, 0, &effect_word) != 0) {
        uint32_t target = effect_word;
        uint32_t target_player = target & 0xff;
        uint32_t target_place = (target >> 8) & 0xff;
        if (!PLACE_OF(target_player, target_place)->defense) {
            CALL(Effect_SwitchPosition, effect, target_player, target_place, 0, 0);
        }
    }
    return 0;
}
