#include "../cards.h"

GAME_FN(0x5a7100, CDECLCALL, uint32_t, Standby_AskSinisterSerpent, (uint32_t player))
{
    uint32_t step = ENDING, *card = (uint32_t *)(ADDR(Player_Grave) + (player & 1) * SIDE);
    if (step > 1 || step == 1 && !ANSWER) return 1;
    int i = (COUNT(player, 6) & 0xff) - 1;
    for (; i >= 0; i--) if (KIND(card[i] & 0xfff) == 0x1da && !CALL(Card_IsProhibited, card[i] & 0xfff, SERIAL(card[i]))) break;
    if (i < 0) return 1;
    if (step) {
        CALL(Event_ShowEffectAt, player, 0xe, card[i] & 0xfff, SERIAL(card[i]));
        CALL(Grave_ToHand, player, card + i);
        ENDING_STEP(ENDING - 1);
        return 0;
    }
    if (COMPUTER(player)) ANSWER = 1;
    else { SHOW_NAME(0x80, 0xd0, CALL(Card_FromKind, 0x1da)); YES_OR_NO(1, 0); }
    ENDING_STEP(ENDING + 1);
    return 0;
}
