#include "../cards.h"

/* Swords of Revealing Light: at its step, turn the opponent's face-down monsters face up */
GAME_FN(0x585170, CDECLCALL, uint16_t, Run_SwordsOfRevealingLight, (uint8_t *cmd)) {
    if (FIELD(uint8_t, cmd, 4) & 4)
        return 0;
    if (Ask_RunStep != 0x80)
        return 0;

    for (uint32_t place = 0; place < 5; place++) {
        uint32_t side = 1u - (FIELD(uint8_t, cmd, 2) & 1);
        Place *slot = PLACE_OF(side, place);
        if (slot->card.id != 0 && !slot->face_up)
            CALL(Place_TurnOverBy, cmd, side, place, 1);
    }
    return 0x7f;
}
