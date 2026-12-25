#include "../types/cursor.h"

/* Big Eye's effect: pick a card of the deck and put it on top of it */
GAME_FN(0x584390, CDECLCALL, uint16_t, Run_BigEye, (Effect *effect)) {
    uint8_t step = Ask_RunStep;

    if (step == 0x7e) {
        CALL(Deck_PutPickedOnTop, effect->player);
        return 0;
    }
    if (step == 0x7f) {
        CALL(Selection_Open, effect->player, 0xb, KIND_BIG_EYE, 0);
        return 0x7e;
    }
    if (step == 0x80) {
        uint32_t player = effect->player;
        if (PLAYER_OF(player)->deck_count != 0 && !IS_COMPUTER(player)) {
            CALL(Dialog_SetText, 0xf5);     /* "Switch the order of your cards." */
            CALL(Dialog_SetKind, DIALOG_MESSAGE, 0);
            return 0x7f;
        }
    }
    return 0;
}
