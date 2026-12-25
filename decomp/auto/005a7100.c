#include "../cards.h"

/* asks whether card 0x1da should come back from the grave, once for every copy there */
GAME_FN(0x5a7100, CDECLCALL, uint32_t, AskReturn_5a7100, (uint32_t player))
{
    uint32_t step = ENDING, *card = (uint32_t *)(Player_Grave + (player & 1) * SIDE);
    if (step > 1 || step == 1 && !ANSWER) return 1;
    int i = (COUNT(player, 6) & 0xff) - 1;
    for (; i >= 0; i--) if (KIND(card[i] & 0xfff) == 0x1da && !CALL(Card_IsProhibited, card[i] & 0xfff, SERIAL(card[i]))) break;
    if (i < 0) return 1;
    if (step) {
        CALL(Event_PostCardEvent, player, 0xe, card[i] & 0xfff, SERIAL(card[i]));
        CALL(sub_575c40, player, card + i);
        ENDING_STEP(ENDING - 1);
        return 0;
    }
    if (COMPUTER(player)) ANSWER = 1;
    else { SHOW_NAME(0x80, 0xd0, CALL(Card_FromKind, 0x1da)); YES_OR_NO(1, 0); }
    ENDING_STEP(ENDING + 1);
    return 0;
}
