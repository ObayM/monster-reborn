#include "../types/cursor.h"
#include "../types/events.h"

/* The coin toss of the effect: if the guess was right the player draws up to five cards, otherwise he gets a mark. */
GAME_FN(0x58ed20, CDECLCALL, uint16_t, Run_Gamble, (Effect *effect))
{
    if (effect->negated) return 0;

    uint32_t step = Ask_RunStep;
    if (step == 0x7f) {
        uint32_t roll = CALL(Rand_Range, 2);
        CALL(Event_Post, ((roll & 0xffff0000u) | effect->from) << 15 | EVENT_TOSS_COIN,
             Dialog_Answer, roll, effect->place);

        if (roll == Dialog_Answer) {
            uint32_t player = effect->player;
            uint32_t count = PLAYER_OF(player)->hand_count;
            if (count < 5) CALL(Player_Draw, player, 5 - count);
        } else {
            CALL(Player_AddMark, effect->player, effect->id, 0x23);
        }
        return 0xa;
    }
    if (step != 0x80) return 0;

    if (IS_COMPUTER(effect->player)) {
        Dialog_Answer = (uint16_t)CALL(Rand_Range, 2);
        return 0x7f;
    }
    CALL(Dialog_SetText, 0x38);     /* "Coin-toss Selection:" */
    CALL(Dialog_SetKind, DIALOG_COIN, 0);
    return 0x7f;
}
