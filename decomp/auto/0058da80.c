#include "../types/cursor.h"
#include "../types/events.h"

/* Fairy Box: the attacked player guesses a coin toss to stop the attack */
GAME_FN(0x58da80, CDECLCALL, uint16_t, Run_FairyBox, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint32_t from = effect->from;
    Place *place = PLACE_OF(from & 1, (from >> 1) & 0x1f);

    if (place->card.id != effect->id)
        return 0;

    uint32_t step = Ask_RunStep;

    if (step == 0x7f) {
        uint32_t toss = CALL(Rand_Range, 2);

        CALL(Event_Post, (((toss & 0xffff0000u) | from) << 15) | EVENT_TOSS_COIN, Dialog_Answer, toss,
             (from >> 1) & 0x1f);

        if (toss == Dialog_Answer)
            CALL(Event_AddLink, from & 1, TABLE_SPOT(from & 1, (from >> 1) & 0x1f),
                 FIELD(uint16_t, effect, 0x10), LINK_WHILE_OUT);
        return 0x0a;
    }

    if (step == 0x80) {
        if ((from & 0xfc0) != 0x480)
            return 0;

        uint32_t player = from & 1;
        if (FIELD(uint8_t, effect, 0x10) == player)
            return 0;

        if (IS_COMPUTER(player)) {
            Dialog_Answer = (uint16_t)CALL(Rand_Range, 2);
        } else {
            CALL(Dialog_SetText, STR(0x38, "Coin-toss Selection:"));
            CALL(Dialog_SetKind, DIALOG_COIN, 0);
        }
        return 0x7f;
    }

    return 0;
}
