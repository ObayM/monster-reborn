#include "../types/duel.h"

/* Swords of Revealing Light: at its step, turn the opponent's face-down monsters face up */
GAME_FN(0x585170, CDECLCALL, uint16_t, Run_SwordsOfRevealingLight, (Effect *effect)) {
    if (effect->negated || Ask_RunStep != 0x80)
        return 0;

    for (uint32_t place = 0; place < 5; place++) {
        uint32_t side = 1 - effect->player;
        Place *slot = PLACE_OF(side, place);
        if (slot->card.id != 0 && !slot->face_up)
            CALL(Place_TurnOverBy, effect, side, place, 1);
    }
    return 0x7f;
}
