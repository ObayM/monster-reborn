#include "../types/duel.h"

/* also judges Widespread Ruin and Magic Arm Shield, which both need a monster on the other side */
GAME_FN(0x581210, CDECLCALL, uint32_t, CanUse_MirrorForce, (Effect *effect, Effect *cause, uint32_t when)) {
    if (when != 0)
        return 0;
    if (effect->index != 0x12)
        return 0;
    if ((uint8_t)effect->value == effect->player)
        return 0;

    switch ((uint16_t)CALL(Card_Kind, effect->id)) {
    case KIND_WIDESPREAD_RUIN: {
        Place *place = &PLAYERS[effect->player ^ 1].places[PLACE_MONSTER];
        for (int i = 0; i < 5; ++i, ++place) {
            if (place->card.id != 0 && place->face_up && !place->defense)
                return 1;
        }
        return 0;
    }
    case KIND_MAGIC_ARM_SHIELD:
        if (CALL(Field_CountMonsters, effect->player) == 0)
            return 0;
        return CALL(Field_CountFreeZones, effect->player) != 0;
    case KIND_MIRROR_FORCE: {
        Place *place = &PLAYERS[effect->player ^ 1].places[PLACE_MONSTER];
        for (int i = 0; i < 5; ++i, ++place) {
            if (place->card.id != 0 && !place->defense)
                return 1;
        }
        return 0;
    }
    }
    return 0;
}
