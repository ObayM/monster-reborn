#include "../types/duel.h"

/* where Tailor of the Fickle may move the equip */
GAME_FN(0x595690, CDECLCALL, uint32_t, Target_NewEquipHolder, (Effect *effect, Effect *cause, uint32_t target_spot)) {
    uint32_t target_player = target_spot & 0xff;
    uint32_t target_place = target_spot >> 8 & 0xff;

    uint32_t equipped_player = CALL(Effect_GetTarget, effect, 0) & 0xff;
    uint32_t equipped_place = CALL(Effect_GetTarget, effect, 0) >> 8 & 0xff;
    uint32_t attached = CALL(Place_AttachedTo, equipped_player, equipped_place) & 0xffff;

    if (CALL(Place_CanBeTargeted, target_player, target_place) == 0) {
        return 0;
    }

    if (PLACE_OF(equipped_player, equipped_place)->in_use && attached == 0xffff) {
        uint32_t other = CALL(Effect_GetTarget, cause, 0);
        uint32_t target = target_place << 8 | target_player;
        if (other == target) {
            return 0;
        }
        if (CALL(Place_EquipFits, equipped_player, equipped_place, target_player, target_place) != 0) {
            return 1;
        }
        return 0;
    } else {
        uint32_t target = target_place << 8 | target_player;
        if (attached == target) {
            return 0;
        }
        if (CALL(Place_EquipFits, equipped_player, equipped_place, target_player, target_place) != 0) {
            return 1;
        }
        return 0;
    }
}
