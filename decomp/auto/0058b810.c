#include "../cards.h"

/* points for one card and more for each of its kind in the grave: 0x474 gives the owner 1000 and 500 each, 0x518 costs the opponent 700 and 300 each */
GAME_FN(0x58b810, CDECLCALL, uint16_t, Effect_58b810, (uint8_t *card))
{
    if (card[4] & 4) return 0;
    switch (KIND(EFFECT_ID(card))) {
    case 0x474:
        CALL(sub_5787f0, OWNER(card), 1000);
        for (int n = 0; n < (int)CALL(Player_CountCardsWithId_56cbd0, OWNER(card), CALL(Card_GetId, EFFECT_ID(card))); n++) CALL(sub_5787f0, OWNER(card), 500);
        break;
    case 0x518:
        CALL(sub_5784e0, 1 - OWNER(card), 700);
        for (int n = 0; n < (int)CALL(Player_CountCardsWithId_56cbd0, OWNER(card), CALL(Card_GetId, EFFECT_ID(card))); n++) CALL(sub_5784e0, 1 - OWNER(card), 300);
    }
    return 0;
}
