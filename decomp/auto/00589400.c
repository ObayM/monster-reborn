#include "../cards.h"

/* Enemy Controller: switches the target monster's battle position */
GAME_FN(0x589400, CDECLCALL, uint16_t, Run_EnemyController, (uint32_t effect_word)) {
    uint8_t *effect = (uint8_t *)effect_word;
    if ((*(uint8_t *)(effect + 4) & 4) != 0) {
        return 0;
    }
    if (CALL(Effect_TargetIsThere, effect, 0, &effect_word) != 0) {
        uint32_t target = effect_word;
        uint32_t target_player = target & 0xff;
        uint32_t target_place = (target >> 8) & 0xff;
        if ((*(uint8_t *)(ADDR(Place_Flags) + target_place * 0x90 + (target & 1) * 0xd44) & 1) == 0) {
            CALL(Effect_SwitchPosition, effect, target_player, target_place, 0, 0);
        }
    }
    return 0;
}
