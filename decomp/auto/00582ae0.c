#include "../types/battle.h"

/* The attacker must be a face up Right or Left Arm of the Forbidden One */
GAME_FN(0x582ae0, CDECLCALL, uint32_t, CanUse_MaskOfWeakness, (Effect *effect)) {
    uint32_t kind = effect->index;
    if (kind != KIND_RIGHT_ARM_OF_THE_FORBIDDEN_ONE && kind != KIND_LEFT_ARM_OF_THE_FORBIDDEN_ONE) return 0;

    uint32_t attacker = BATTLE.attacker;
    uint32_t place_index = BATTLE.attacker_place;
    Place *place = PLACE_OF(attacker, place_index);
    if (place->card.id == 0) return 0;
    if (!place->face_up) return 0;
    return CALL(Place_CanBeTargeted, attacker, place_index) != 0;
}
