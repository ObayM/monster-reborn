#include "../types/duel.h"

/* Curse of Fiend: switches every face-down attack position monster on both sides */
GAME_FN(0x589860, CDECLCALL, uint16_t, Run_CurseOfFiend, (Effect *effect)) {
    if (effect->negated)
        return 0;

    for (uint32_t round = 0; round < 2; round++) {
        uint32_t side = round == 0 ? effect->player : 1u - effect->player;

        for (uint32_t slot = 0; slot < 5; slot++) {
            Place *place = PLACE_OF(side, slot);
            if (place->card.id == 0)
                continue;
            if (CALL(Effect_SwitchPosition, effect, side, slot, place->defense && !place->face_up, 1) != 0)
                CALL(Place_ChangeFlag, side, slot, PLACE_FLAG_POSITION_LOCKED, 1);
        }
    }
    return 0;
}
